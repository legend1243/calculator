IN = main.c unbuffered.c
OUT = ./build/calculator2-gcc-win-x64.exe
OUTW = ./build/index.mjs
LIBW = -sASYNCIFY --js-library=../node_modules/xterm-pty/emscripten-pty.js

all: build c-build

release: clean build c-build wasm-build
	
build:
	mkdir -p build

c-build:
	gcc $(IN) -o $(OUT) -lm \
	-Wall -Wextra -Wpedantic \
	-Wshadow -Wconversion -Wsign-conversion \
	-Wformat=2 -Wundef \
	-Werror=implicit-function-declaration \
	-g3 -Og \
	-fno-omit-frame-pointer

wasm-build:
	emcc $(IN) -o $(OUTW) $(LIBW) -lm -Wall -Wextra -Wpedantic

clean:
	rm -rf ./build

run:
	$(OUT)

.PHONY: all build c-build wasm-build clean