# Color Balls I Remastered

Color Balls I Remastered is based on a very old cballs.exe DOS game initially
released by I. Karpukhin / The Elite Crew in 1992. It reproduces the original
graphics and game mechanics but has a source code and can be compiled for the
Windows and DOS32 platforms using either MinGW or Open Watcom compilers. The
reconstruction was made by three stage remastering of the original cballs.exe:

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
