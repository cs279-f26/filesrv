CC      ?= cc
CFLAGS  ?= -O2 -g -Wall -Wextra
LDFLAGS ?=

all: filesrv

filesrv: src/main.c src/fetch.c src/fetch.h
	$(CC) $(CFLAGS) -o $@ src/main.c src/fetch.c $(LDFLAGS)

test: filesrv
	sh tests/run.sh ./filesrv

clean:
	rm -f filesrv

.PHONY: all test clean
