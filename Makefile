CC = gcc
CLINKS = -lm
CFLAGS = -Wall -Wextra -g -O3 -Iinclude -flto -std=c23

sources = $(wildcard src/*.c)
objects = $(patsubst src/%.c,build/%.o,$(sources))
executable = pike

.PHONY: all debug

all: $(executable)

debug: clean $(executable)

$(executable): $(objects)
	$(CC) $(CFLAGS) $^ $(CLINKS) -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) $(CLINKS) -c $< -o $@

build:
	mkdir -p build

.PHONY: clean

clean:
	rm -f $(executable) $(objects)

