#include "common.h"

/* Separate path and count snapshots for the E905, E907, and E908 model swaps. */
char nbBossModelPath[0x40] __attribute__((section(".bss")));
u16 nbE905SavedPartyCount[20] __attribute__((section(".bss")));
char nbModelFileName[0x40] __attribute__((section(".bss")));
u16 nbE907SavedPartyCount[20] __attribute__((section(".bss")));
char nbE908ModelPath[0x40] __attribute__((section(".bss")));
u16 nbE908SavedPartyCount[20] __attribute__((section(".bss")));

SIZE_CHECK(nbBossModelPathBytes, nbBossModelPath, 0x40);
SIZE_CHECK(nbE905SavedPartyCountBytes, nbE905SavedPartyCount, 0x28);
SIZE_CHECK(nbModelFileNameBytes, nbModelFileName, 0x40);
SIZE_CHECK(nbE907SavedPartyCountBytes, nbE907SavedPartyCount, 0x28);
SIZE_CHECK(nbE908ModelPathBytes, nbE908ModelPath, 0x40);
SIZE_CHECK(nbE908SavedPartyCountBytes, nbE908SavedPartyCount, 0x28);
