CFLAGS ?= -O3 -ffast-math -Wall -Wno-misleading-indentation -Wno-unused-function
fjordrally: main.c gfx.h audio.h input.h track.h sprites.h
	$(CC) $(CFLAGS) $< -o $@ $(shell sdl2-config --cflags --libs) -lm
# Nettversjon: krever emscripten, eller bruk "make web-docker"
web: main.c gfx.h audio.h input.h track.h sprites.h web/index.html
	mkdir -p dist && cp web/index.html dist/
	emcc -O3 -ffast-math main.c -o dist/fjordrally.js -sUSE_SDL=2 -sINITIAL_MEMORY=134217728 -sSTACK_SIZE=1048576 -sENVIRONMENT=web -sEXPORTED_RUNTIME_METHODS=ccall
web-docker:
	docker run --rm -u $$(id -u):$$(id -g) -e EM_CACHE=/tmp/emcache -v "$(CURDIR)":/src -w /src emscripten/emsdk:3.1.74 make web
.PHONY: web web-docker clean
clean:
	rm -f fjordrally
	rm -rf dist
