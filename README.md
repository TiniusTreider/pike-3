# pike

Pike is a UCI-compatible chess engine written entirely in C23 with no external dependencies.

## usage

`./pike` runs the engine

## build

Unix-based systems: Run `make` in the project root to build the executable. Run `./pike` for the engine, and run `make clean` to remove build files and the executable. `make again` and `make debug` are also available.

Windows: Download `MinGW-w64` and `GNU Make` and follow the instructions for Unix-based systems. MSVC compatability is untested.

## UCI

Pike has full UCI support with some extensions. `register` is ignored.

`go perft <depth>` - Runs a perft divide on the current position with the given depth.

`position kiwipete` - Built-in position (https://chessprogramming.org/Perft_Results#position-2), good for debugging move generation errors in this or another engine.

`d` - Prints the current position with ANSI-colored Unicode. Make sure your terminal supports both.

