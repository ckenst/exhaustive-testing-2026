CC ?= cc
CFLAGS ?= -O2
CFLAGS += -std=gnu11 -Wall -Wextra -pthread

all: sqrt32 myers

sqrt32: sqrt32.c common.h
	$(CC) $(CFLAGS) sqrt32.c -o $@ -lm

myers: myers.c common.h
	$(CC) $(CFLAGS) myers.c -o $@

run: all
	./sqrt32
	@echo
	./myers

clean:
	rm -f sqrt32 myers

.PHONY: all run clean
