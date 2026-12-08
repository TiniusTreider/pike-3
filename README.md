# pike

UCI compatible chess engine written entirely in POSIX C23 with no dependencies (exept testing system).

## usage

`./pike` runs the engine

## build

Run `make` in project root on Unix-based systems to compile, and `make clean` to remove build files and compiled binary. To compile on Windows, download `MinGW-w64` and `GNU Make` and do the same.

## UCI

Pike has full UCI support and some extra commands for debugging or ease-of-use.

`go perft <depth>` - Runs a perft divide on the current position with the given depth.

`position kiwipete` - Built-in position (https://chessprogramming.org/Perft_Results#position-2), good for debugging move generation errors in this or another engine.

`d` - Prints the current position with ANSI-colored Unicode. Make sure your terminal supports both.

