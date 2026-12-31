IN = main.c unbuffered.c
OUT = .\build\calc.exe
OUTW = .\build\index.mjs
LIB =  -sASYNCIFY --js-library=../node_modules/xterm-pty/emscripten-pty.js
all:
	emcc $(IN) -o $(OUTW) $(LIB)
	gcc $(IN) -o $(OUT)