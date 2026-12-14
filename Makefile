.PHONY: all functional

all: functional

functional:
	gcc ./main.c -o ./_out/main
	./_out/main