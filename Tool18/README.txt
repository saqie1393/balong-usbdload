Tool18 - Balong file tools (Windows x64)

Extract the entire ZIP into a writable folder and open Tool18.cmd.
Enter or paste a file path when prompted. Full paths may contain spaces.
Extraction writes ptable.bin in the toolkit folder. Use a copy of your loader
with option 4, which replaces the table in the selected file in place.
Option 6 writes an output file. Review the tool output to see whether a patch
signature was found.

The three executables can also be run directly from a command prompt.

Build from source
-----------------
Run the following commands with Zig 0.15.2 in the repository root or in the
source directory supplied with the ZIP. Copy the resulting executables next
to Tool18.cmd if you rebuild them.

zig cc -target x86_64-windows-gnu -std=c11 -O2 ptable-list.c parts.c -o ptable-list.exe
zig cc -target x86_64-windows-gnu -std=c11 -UWIN32 -O2 -Iwinbuild/shared ptable-injector.c parts.c winbuild/shared/getopt.c -o ptable-injector.exe
zig cc -target x86_64-windows-gnu -std=c11 -UWIN32 -O2 -Iwinbuild/shared loader-patch.c patcher.c winbuild/shared/getopt.c -o loader-patch.exe

See LICENSE and the notices in winbuild/shared/getopt.c and getopt.h.
