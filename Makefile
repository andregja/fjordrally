CFLAGS ?= -O3 -ffast-math -Wall -Wno-misleading-indentation -Wno-unused-function
fjordrally: main.c gfx.h audio.h input.h track.h sprites.h
	$(CC) $(CFLAGS) $< -o $@ $(shell sdl2-config --cflags --libs) -lm
clean:
	rm -f fjordrally
