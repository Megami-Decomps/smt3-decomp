/* hd_memdump: read a module's unpacked image out of a running process.
 *
 * The SMT3HD PC build's GameAssembly.dll is packed on disk: the il2cpp
 * registration tables tools/hd_metadata.c needs exist only once the game has
 * started. This waits for the process and the module, lets the unpacker
 * settle, and reads the module's committed pages (read-only access: nothing
 * in the process is written). The output is a PE whose file offsets equal
 * RVAs and whose ImageBase is the runtime base, with the headers taken from
 * the on-disk file in case the packer scrubbed them in memory.
 *
 * Windows only. Build with MinGW or MSVC:
 *   x86_64-w64-mingw32-gcc -O2 -o build/hd_memdump.exe tools/hd_memdump.c -lpsapi
 * Run, then start the game (Steam app 1413480) and wait for the title:
 *   build/hd_memdump.exe smt3hd.exe GameAssembly.dll \
 *       <steam>/smt3hd/GameAssembly.dll build/GameAssembly.flat.dll [settle_s]
 *
 * See docs/hd-port-evidence.md. */

#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static DWORD find_process(const char *exe)
{
    PROCESSENTRY32 e;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    DWORD pid = 0;

    if (snap == INVALID_HANDLE_VALUE) {
        return 0;
    }
    e.dwSize = sizeof e;
    if (Process32First(snap, &e)) {
        do {
            if (_stricmp(e.szExeFile, exe) == 0) {
                pid = e.th32ProcessID;
            }
        } while (Process32Next(snap, &e));
    }
    CloseHandle(snap);
    return pid;
}

static int find_module(HANDLE h, const char *name, BYTE **base, DWORD *size)
{
    HMODULE mods[2048];
    DWORD need = 0, i;
    char buf[MAX_PATH];

    if (!EnumProcessModulesEx(h, mods, sizeof mods, &need, LIST_MODULES_ALL)) {
        return 0;
    }
    for (i = 0; i < need / sizeof(HMODULE) && i < 2048; i++) {
        MODULEINFO mi;
        if (GetModuleBaseNameA(h, mods[i], buf, sizeof buf) &&
            _stricmp(buf, name) == 0 &&
            GetModuleInformation(h, mods[i], &mi, sizeof mi)) {
            *base = mi.lpBaseOfDll;
            *size = mi.SizeOfImage;
            return 1;
        }
    }
    return 0;
}

/* Copy every committed, readable page of [base, base + size). */
static SIZE_T read_image(HANDLE h, BYTE *base, DWORD size, BYTE *img)
{
    BYTE *addr = base, *end = base + size;
    SIZE_T got = 0;

    while (addr < end) {
        MEMORY_BASIC_INFORMATION mbi;
        BYTE *rend;
        if (!VirtualQueryEx(h, addr, &mbi, sizeof mbi)) {
            break;
        }
        rend = (BYTE *)mbi.BaseAddress + mbi.RegionSize;
        if (rend > end) {
            rend = end;
        }
        if (mbi.State == MEM_COMMIT && mbi.Protect != 0 &&
            !(mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD))) {
            BYTE *p = addr;
            while (p < rend) {
                SIZE_T n = (SIZE_T)(rend - p) < 0x100000 ? (SIZE_T)(rend - p)
                                                          : 0x100000;
                SIZE_T rd = 0;
                if (ReadProcessMemory(h, p, img + (p - base), n, &rd)) {
                    got += rd;
                }
                p += n;
            }
        }
        addr = rend;
    }
    return got;
}

/* Headers from disk; ImageBase = runtime base; raw layout = virtual. */
static int fix_headers(BYTE *img, DWORD size, const char *disk, BYTE *base)
{
    BYTE hdr[0x1000];
    FILE *f = fopen(disk, "rb");
    DWORD lfanew, i;
    WORD nsec, optsz;
    DWORD sec, end;
    ULONGLONG ib = (ULONGLONG)(ULONG_PTR)base;

    if (f == NULL || fread(hdr, 1, sizeof hdr, f) != sizeof hdr) {
        fprintf(stderr, "hd_memdump: cannot read %s\n", disk);
        if (f) {
            fclose(f);
        }
        return 0;
    }
    fclose(f);
    memcpy(&lfanew, hdr + 0x3C, 4);
    if (lfanew > 0xE00 || memcmp(hdr + lfanew, "PE\0\0", 4) != 0) {
        fprintf(stderr, "hd_memdump: %s is not a PE\n", disk);
        return 0;
    }
    memcpy(&nsec, hdr + lfanew + 6, 2);
    memcpy(&optsz, hdr + lfanew + 20, 2);
    sec = lfanew + 24 + optsz;
    end = sec + 40u * nsec;
    if (end > sizeof hdr || end > size) {
        return 0;
    }
    memcpy(img, hdr, end);
    memcpy(img + lfanew + 24 + 24, &ib, 8);
    for (i = 0; i < nsec; i++) {
        DWORD vsize, va;
        memcpy(&vsize, img + sec + 40 * i + 8, 4);
        memcpy(&va, img + sec + 40 * i + 12, 4);
        memcpy(img + sec + 40 * i + 16, &vsize, 4); /* SizeOfRawData */
        memcpy(img + sec + 40 * i + 20, &va, 4);    /* PointerToRawData */
    }
    return 1;
}

int main(int argc, char **argv)
{
    const char *exe, *mod, *disk, *out;
    DWORD settle = 45, pid = 0, size = 0, waited;
    HANDLE h;
    BYTE *base = NULL, *img;
    SIZE_T got;
    FILE *f;

    if (argc < 5) {
        fprintf(stderr, "usage: hd_memdump PROCESS.exe MODULE.dll "
                        "ONDISK_MODULE OUT [settle_seconds]\n");
        return 2;
    }
    exe = argv[1];
    mod = argv[2];
    disk = argv[3];
    out = argv[4];
    if (argc > 5) {
        settle = (DWORD)atoi(argv[5]);
    }

    for (waited = 0; pid == 0 && waited < 300; waited += 2) {
        pid = find_process(exe);
        if (pid == 0) {
            Sleep(2000);
        }
    }
    if (pid == 0) {
        fprintf(stderr, "hd_memdump: %s did not start within 5 minutes\n", exe);
        return 1;
    }
    h = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pid);
    if (h == NULL) {
        fprintf(stderr, "hd_memdump: OpenProcess failed (%lu)\n", GetLastError());
        return 1;
    }
    for (waited = 0; waited < 120 && !find_module(h, mod, &base, &size);
         waited += 2) {
        Sleep(2000);
    }
    if (base == NULL) {
        fprintf(stderr, "hd_memdump: %s never loaded\n", mod);
        return 1;
    }
    printf("pid %lu, %s at %p, %#lx bytes; settling %lus\n", pid, mod,
           (void *)base, size, settle);
    fflush(stdout);
    Sleep(settle * 1000);

    img = calloc(1, size);
    if (img == NULL) {
        fprintf(stderr, "hd_memdump: out of memory\n");
        return 1;
    }
    got = read_image(h, base, size, img);
    CloseHandle(h);
    if (!fix_headers(img, size, disk, base)) {
        return 1;
    }
    f = fopen(out, "wb");
    if (f == NULL || fwrite(img, 1, size, f) != size) {
        fprintf(stderr, "hd_memdump: cannot write %s\n", out);
        return 1;
    }
    fclose(f);
    printf("read %#llx of %#lx bytes; wrote %s (base %p)\n",
           (unsigned long long)got, size, out, (void *)base);
    return 0;
}
