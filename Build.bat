@echo off
if not exist Binary mkdir Binary
clang -std=c23 -Wall -Wextra -ffreestanding -nostdlib Source\Enso.c Source\EnsoPlatformWindows.c Source\EnsoGenerateLLVM.c -lkernel32 -lshell32 -o Binary\Enso.exe -Wl,/entry:Main,/subsystem:console,/nodefaultlib