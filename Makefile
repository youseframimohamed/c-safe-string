CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -Iinclude

SRC = src/safe_string.c
TEST = tests/test_safe_string.c

.PHONY: all test clean

all: test_safe_string

test_safe_string: $(SRC) $(TEST)
	$(CC) $(CFLAGS) $(SRC) $(TEST) -o test_safe_string

test: test_safe_string
	./test_safe_string

clean:
	rm -f test_safe_string
