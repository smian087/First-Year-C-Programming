CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -Werror -O2

.PHONY: all test clean

all: add_two_num

add_two_num: add_two_num.c
	$(CC) $(CFLAGS) -o $@ $<

test: add_two_num
	sh tests/test_add_two_num.sh

clean:
	rm -f add_two_num
