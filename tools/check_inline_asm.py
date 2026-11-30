#!/usr/bin/env python3
"""Reject an asm keyword written directly in a C unit.

    python3 tools/check_inline_asm.py src/smt3/sdf/sdfTex.c [--all]

Every form has a macro home: emitted EE instructions in include/ps2asm.h, a
compiler constraint or a symbol name in a FAKEMATCH_ASM_* macro in
include/common.h. Only C units are checked, since headers are where the macros
live; config/inline_asm_allow.txt grandfathers the units that predate the rule.

FAKEMATCH_ASM_* macros are a last resort for a function that otherwise matches:
a few localized constraints on live values, never a rewrite in macros. A function
may use MAX_FAKEMATCH_PER_FUNCTION of them. config/fakematch_budget.txt freezes
the older functions that already use more; a listed function fails if it grows. The budget
only goes down: `--shrink` lowers entries to the current count and never raises
one. Raising a budget, or adding a function, needs the maintainer's approval.
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ALLOW_FILE = ROOT / "config" / "inline_asm_allow.txt"
MACRO_HOME = Path("include/ps2asm.h")
CONSTRAINT_HOME = Path("include/common.h")
BUDGET_FILE = ROOT / "config" / "fakematch_budget.txt"
FAKEMATCH = re.compile(r"\bFAKEMATCH_ASM_\w+")
ASM_KEYWORD = re.compile(r"\b(?:__asm__|__asm|asm)\b")


def load_allowlist() -> set[Path]:
    if not ALLOW_FILE.exists():
        return set()
    paths = set()
    for line in ALLOW_FILE.read_text().splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            paths.add(Path(line))
    return paths


MAX_FAKEMATCH_PER_FUNCTION = 4
Budget = dict[tuple[Path, str], int]
FILE_SCOPE = "<file>"
NOT_A_NAME = {"__attribute__", "if", "while", "for", "switch", "sizeof", "defined"}


def load_budget() -> Budget:
    budget = {}
    if BUDGET_FILE.exists():
        for line in BUDGET_FILE.read_text().splitlines():
            line = line.split("#", 1)[0].strip()
            if line:
                name, func, count = line.rsplit(None, 2)
                budget[(Path(name), func)] = int(count)
    return budget


def write_budget(budget: Budget) -> None:
    header = [line for line in BUDGET_FILE.read_text().splitlines()
              if line.startswith("#")] if BUDGET_FILE.exists() else []
    rows = [f"{path} {func} {count}"
            for (path, func), count in sorted(budget.items())
            if count > MAX_FAKEMATCH_PER_FUNCTION]
    BUDGET_FILE.write_text("\n".join(header + rows) + "\n")


def code_view(text: str) -> str:
    """The text with comments and literal bodies blanked, positions preserved."""
    view = list(text)
    i, n = 0, len(text)
    while i < n:
        c = text[i]
        two = text[i:i + 2]
        if two == "//":
            while i < n and text[i] != "\n":
                view[i] = " "
                i += 1
        elif two == "/*":
            end = text.find("*/", i + 2)
            end = n if end < 0 else end + 2
            for j in range(i, end):
                if text[j] != "\n":
                    view[j] = " "
            i = end
        elif c in "\"'":
            start = i
            i += 1
            while i < n and text[i] != c:
                i += 2 if text[i] == "\\" else 1
            i = min(i + 1, n)
            for j in range(start + 1, i - 1):
                if text[j] != "\n":
                    view[j] = " "
        else:
            i += 1
    return "".join(view)


def source_view(path: Path) -> tuple[str, str, list[int]]:
    """The raw text, its comment-free view with spliced lines joined, and the
    raw offset of each view character."""
    text = (ROOT / path).read_text(errors="replace")
    # C removes escaped newlines before recognizing tokens or comments. An asm
    # keyword may span physical lines, and a // comment may continue across one.
    # Keep original offsets so diagnostics still name the physical source line.
    offsets = []
    pieces = []
    start = 0
    for splice in re.finditer(r"\\\r?\n", text):
        pieces.append(text[start:splice.start()])
        offsets.extend(range(start, splice.start()))
        start = splice.end()
    pieces.append(text[start:])
    offsets.extend(range(start, len(text)))
    return text, code_view("".join(pieces)), offsets


def violations(path: Path) -> list[int]:
    """The lines of the unit that spell an asm keyword themselves."""
    text, view, offsets = source_view(path)
    return [text.count("\n", 0, offsets[m.start()]) + 1
            for m in ASM_KEYWORD.finditer(view)]


def function_ranges(view: str) -> list[tuple[int, int, str]]:
    """(start, end, name) of each top-level function body in the view."""
    code = re.sub(r"(?m)^[ \t]*#.*$", lambda m: " " * len(m.group()), view)
    ranges = []
    depth = stmt_start = body_start = 0
    name = ""
    for i, c in enumerate(code):
        if c == "{":
            if depth == 0:
                header = code[stmt_start:i]
                names = [m.group(1) for m in re.finditer(r"\b(\w+)\s*\(", header)
                         if m.group(1) not in NOT_A_NAME]
                is_function = header.rstrip().endswith(")") and "=" not in header
                name = names[0] if is_function and names else ""
                body_start = i
            depth += 1
        elif c == "}" and depth > 0:
            depth -= 1
            if depth == 0:
                if name:
                    ranges.append((body_start, i, name))
                stmt_start = i + 1
        elif c == ";" and depth == 0:
            stmt_start = i + 1
    return ranges


def fakematch_uses(path: Path) -> dict[str, list[int]]:
    """The lines that use a FAKEMATCH_ASM_* macro, by enclosing function."""
    text, view, offsets = source_view(path)
    ranges = function_ranges(view)
    uses: dict[str, list[int]] = {}
    for m in FAKEMATCH.finditer(view):
        func = next((n for lo, hi, n in ranges if lo <= m.start() <= hi), FILE_SCOPE)
        if func == FILE_SCOPE and m.group() == "FAKEMATCH_ASM_NAME":
            continue
        uses.setdefault(func, []).append(text.count("\n", 0, offsets[m.start()]) + 1)
    return uses


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("sources", nargs="*", type=Path)
    parser.add_argument("--all", action="store_true", help="check every C unit under src/")
    parser.add_argument("--shrink", action="store_true",
                        help="lower config/fakematch_budget.txt to the current counts")
    args = parser.parse_args()

    if args.shrink:
        budget = load_budget()
        current = {}
        for path in {p for p, _ in budget}:
            for func, lines in fakematch_uses(path).items():
                current[(path, func)] = len(lines)
        budget = {key: min(count, current.get(key, 0)) for key, count in budget.items()}
        write_budget(budget)
        return

    sources = [p if not p.is_absolute() else p.relative_to(ROOT) for p in args.sources]
    if args.all:
        sources += [p.relative_to(ROOT) for p in sorted(ROOT.glob("src/**/*.c"))]
    allowed = load_allowlist()
    budget = load_budget()

    failed = False
    for path in dict.fromkeys(sources):
        for line in [] if path in allowed else violations(path):
            print(f"{path}:{line}: a C unit does not spell asm itself; emitted "
                  f"instructions go in {MACRO_HOME}, a compiler constraint or a "
                  f"symbol name in a FAKEMATCH_ASM_* macro in {CONSTRAINT_HOME} "
                  f"(docs/CONTRIBUTING.md)", file=sys.stderr)
            failed = True
        for func, lines in fakematch_uses(path).items():
            limit = max(budget.get((path, func), 0), MAX_FAKEMATCH_PER_FUNCTION)
            if len(lines) > limit:
                print(f"{path}:{lines[0]}: {func} has {len(lines)} FAKEMATCH_ASM_* uses, "
                      f"limit {limit}. These macros are a last resort, only for a "
                      f"function that otherwise matches, to constrain a few live values: "
                      f"restructure the C instead. Do not raise the limit or add to "
                      f"{BUDGET_FILE.relative_to(ROOT)} without the maintainer's approval "
                      f"(docs/CONTRIBUTING.md)",
                      file=sys.stderr)
                failed = True
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
