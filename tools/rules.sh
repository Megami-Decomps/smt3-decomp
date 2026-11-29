#!/bin/sh
# The `rules` verb: build tools/rules.c if needed and check C units against
# decomp-code-rules with this project's evidence (AGENTS.md, "Code rules").
#
#   tools/rules.sh                          summary over the game units
#   tools/rules.sh --findings [PATH...]     one line per [match] finding
#   tools/rules.sh --pending build/pending.tsv
#
# PATH defaults to src/smt3; SDK and runtime units are outside the count.
set -eu
cd "$(dirname "$0")/.."
mkdir -p build
if [ ! -x build/rules ] || [ tools/rules.c -nt build/rules ]; then
    ${CC:-cc} -O2 -std=c99 -o build/rules tools/rules.c
fi

have_path=0
skip=0
for arg in "$@"; do
    if [ "$skip" = 1 ]; then
        skip=0
        continue
    fi
    case "$arg" in
        --pending|--exclude|--headers|--asm-macros|--helpers|--helper-prefix|--pad-evidence)
            skip=1 ;;
        -*) ;;
        *) have_path=1 ;;
    esac
done
if [ "$have_path" = 0 ]; then
    set -- "$@" src/smt3
fi

exec build/rules \
    --headers include \
    --asm-macros include/ps2asm.h \
    --helper-prefix SDF_VU0_ --helpers config/smt3/hd_sdf_vu0.txt \
    --pad-evidence config/smt3/hd_padding.txt \
    --exclude src/smt3/sdk \
    "$@"
