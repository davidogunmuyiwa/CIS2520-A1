<!--
CIS*2520 — Assignment 1 (Arrays & Lists)

========================
## Build instructions
========================
make            # builds obj/*.o and lib/lib{array,list,mem}.so
make clean      # removes obj/*.o (keeps lib/*.so)

If I run any test executables later, I’ll set the runtime library path:
LD_LIBRARY_PATH=./lib ./bin/<program>

Toolchain/flags used:
- Compile: clang -std=c99 -Wall -pedantic -fPIC -I./src
- Link (shared): clang -shared -fPIC

==============================================
## What I learned about compilation & linking
==============================================
- The difference between compilation (.c → .o) and linking (.o → .so), and why
  separating these steps speeds up rebuilds.
- Building shared libraries requires position-independent code (-fPIC) and
  linking with -shared.
- At runtime, executables locate .so files via LD_LIBRARY_PATH (rpath is another option).
- Header hygiene matters: use include guards and keep declarations in headers
  and definitions in .c files.
- With the provided 'mem' library, the base address from mem_alloc is not guaranteed
  to be 0, so all array indexing must use addr + index.

=================================
## Any issues or surprises met
=================================
- An early local copy of mem.h (from manual copy/paste) was corrupted, which
  caused redefinition and include-loop errors. Replacing it with the official
  instructor copy fixed the problem.
- Makefile error "*** missing separator" was due to using spaces instead of a
  literal TAB at the start of recipe lines.
- Windows CRLF line endings appeared once; normalizing files (sed -i 's/\r$//')
  resolved warnings/build issues.
- I once typed an example placeholder literally (./bin/<your_test>), which caused
  a bash syntax error—this wasn’t a build problem.

==============
## Disclosure
==============
I received help from a friend and consulted Stack Overflow for debugging/build issues.
I used the instructor-provided mem.c and mem.h unchanged. I reviewed, compiled,
and tested my code myself and take responsibility for its correctness and understanding.

-----------------
Repo layout note:
-----------------
A1/
  bin/        (executables; not committed)
  lib/        (shared libraries .so; not committed)
  obj/        (object files .o; not committed)
  src/        (array.c/.h, list.c/.h, mem.c/mem.h)
  Makefile
  README.md

Keep these out of git: bin/, lib/, obj/, *.o, *.so
-->

