.PHONY: all functional procedural

all: functional

functional:
	gcc ./main.c -o ./_out/main.exe
	./_out/main.exe

procedural:
	gcc -DUSE_PROCEDURAL ./main.c -o ./_out/main.exe
	./_out/main.exe
