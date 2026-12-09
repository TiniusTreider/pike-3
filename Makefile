CC = gcc
CDEFS =
CLINKS = -lm
CFLAGS = -Wall -Wextra -g -O3 -Iinclude -flto -std=c23

sources = $(wildcard src/*.c)
objects = $(patsubst src/%.c,build/%.o,$(sources))
executable = pike

.PHONY: all debug again

debug: CDEFS = -DLOGGING

all: $(executable)

debug: again

again: clean $(executable)

$(executable): $(objects)
	$(CC) $(CFLAGS) $^ $(CLINKS) -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) $(CLINKS) $(CDEFS) -c $< -o $@

build:
	mkdir -p build

.PHONY: clean

clean:
	rm -f $(executable) $(objects)

