#include "Enso.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

Arena ArenaCreate() {
    u64 *result = VirtualAlloc(nullptr, 1ULL << 30, MEM_RESERVE, PAGE_READWRITE);
    if (!result || !VirtualAlloc(result, 65536, MEM_COMMIT, PAGE_READWRITE)) {
        ExitProcess(1);
    }
    result[0] = 16;
    result[1] = 65536;
    return result;
}

void ArenaDelete(Arena arena) {
    if (!VirtualFree(arena, 0, MEM_RELEASE)) {
        ExitProcess(1);
    }
}

void *ArenaAllocate(Arena arena, u64 size) {
    u64 *header = arena;
    if (size > (1ULL << 30) - header[0]) {
        ExitProcess(1);
    }

    void *result = (u8 *)arena + header[0];
    header[0] += (size + 7) & ~7ULL;

    if (header[0] > header[1]) {
        u64 end = (header[0] + 65535) & ~65535ULL;
        if (!VirtualAlloc((u8 *)arena + header[1], end - header[1], MEM_COMMIT, PAGE_READWRITE)) {
            ExitProcess(1);
        }
        header[1] = end;
    }

    return result;
}

void Print() {
}

void Main() {
}
