# Color Balls I Remastered

Color Balls I Remastered is a preservation and reconstruction project based on
the original 1992 DOS game CBalls by I. Karpukhin / The Elite Crew. The original
executable was reverse-engineered to reconstruct its game logic and recover
a compilable source code representation. The reconstructed code is not the
original source code and may differ substantially in its internal structure.
It can be compiled for the Windows, DOS32 and GNU/Linux platforms using MinGW,
Open Watcom or GCC compilers.

This non-commercial project aims to preserve the original game's graphics,
mechanics and spirit while making it playable on modern systems.

The reconstruction was made by three stage remastering of the original
cballs.exe real mode executable:

1. Disassembling of the original cballs.exe released by The Elite Crew.
2. Reconstruction of the game logic / possible C source code by means of
   Google Gemini LLM / chat bot.
3. Writing stubs for interaction with OpenBGI library and high resolution
   timers for delays. It is absolutely required to compile the game under
   Windows NT platform.
4. Manual check of game mechanics with correction of errors.
5. Writing stubs for DOS32 platform, i.e. Open Watcom graph.h library and
   running in the protected mode. The original game was already compiled for
   DOS real mode but was too fast even on Pentium I.
6. Refactoring of the obtained draft with adaptation to the modern (and not
   so modern) platforms, addition of extra logic, writing up a documentation.
7. Writing stubs for GNU/Linux, i.e. SDL2_bgi and libXbgi libraries.

The next extensions and changes were made:

1. The game can be controlled by arrows without num lock now.
2. Speed is not defined by CPU clock now even in DOS32 mode.
3. The output was rescaled to the 640x480 resolution to simplify adaptation
   for modern monitors with square pixels (the original game was made for
   EGA with the 640x350 resolution with slightly rectangular pixels)
4. The ball colors were adapted to the VGA colors / true color modes to make
   them more contrasted and color blind friendly.
5. The next figure / ball triple preview was added.
6. The pseudorandom number generator was replaced from `rand` function to
   the MWC64X generator.

## Patches for OpenBGI

## Building

## Copyright and licensing

The project consists of three parts:

1. The remastered game: engine.c, engine.h, gamedata.c, gamedata.h, render.c,
   render.h. These files are partially based on the original executable file
   that was released by I. Karpukin / The Elite Crew.
2. The harness that makes the game compatible with modern platforms: bgi_nt.c,
   bgi_nt.h, bgi_wat.c, bgi_wat.h, osintf.c, osintf.h, CMakeLists.txt,
   Makefile.wat. They were written by Alexey L. Voskov and distributed under
   the Unlicense license conditions.
3. OpenBGI library (openbgi directory) by Daniil Guitelson with some patches
   made by Alexey L. Voskov. It is licensed under LGPL 2.1.
4. SDL2_bgi library (SDL2_bgi directory) by Guido Gonzato licensed under
   Zlib license.

Color Balls I Remastered is a non-commercial preservation and reconstruction
project based on the original CBalls game (1992) by I. Karpukhin / The Elite Crew.

The original source code was not available. The source code in this repository
was reconstructed from the original executable and subsequently adapted and
extended.

The original game's copyright remains with its respective rights holder(s).
No ownership of the original game or its assets is claimed.

The original licensing status is currently unknown. Attempts to contact
the original author for clarification have been unsuccessful. This project is
not affiliated with or endorsed by the original author. If you are the original
author or rights holder, please contact me to discuss the project and
its licensing.

## Emscripten

    $ cd ~
    $ git clone https://github.com/emscripten-core/emsdk
    $ cd emsdk
    $ ./emsdk install latest
    $ ./emsdk activate latest
    $ source ./emsdk_env.sh
    $ emcc -O2 engine.c gamedata.c osintf.c render.c bgi_sdl2_bgi.c SDL2_bgi/SDL2_bgi.c -ISDL2_bgi -sUSE_SDL=2 -sASYNCIFY -sASYNCIFY_STACK_SIZE=65536 -sALLOW_MEMORY_GROWTH=1 --shell-file shell.html -o cballs.html
