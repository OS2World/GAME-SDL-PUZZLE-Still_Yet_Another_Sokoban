# GAME-SDL-PUZZLE-Still_Yet_Another_Sokoban

## 1.02r3 (SDL3)

* **Ctrl+X** quits the game.
* **Alt+Enter** switches between full screen and window.

## 1.02 Release 2 (SDL3)

* This version uses SDL 3 instead of SDL 2. The DLLs it needs are in the release zip; the
  kLIBC runtime (`libcn0`, `libgcc1`) must be installed. Where this file still says SDL2
  below, it describes the earlier release.
* SDL3 for OS/2 is still an alpha port. Building needs the SDL3 tree in `LIBs/LIB-SDL3`
  next to this repository (see the makefile, `SDL3DIR`).
* Tried only in an ArcaOS virtual machine.

An implementation of the popular Sokoban puzzle game. The goal is to push the crates onto the designated squares without getting stuck. Crates can only be pushed forward.

## LICENSE
* GNU GPL V3

## COMPILE TOOLS
* 
 
## AUTHORS
* 

## LINKS
* https://sourceforge.net/projects/sya-sokoban/
