CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c99 -Iinclude

SRC = src/safe_string.c
TEST = tests/test_safe_string.c

TEST_EXECUTABLE = test_safe_string.exe

.PHONY: all test clean

all: $(TEST_EXECUTABLE)

$(TEST_EXECUTABLE): $(SRC) $(TEST)
	$(CC) $(CFLAGS) $(SRC) $(TEST) -o $@

test: $(TEST_EXECUTABLE)
	./$(TEST_EXECUTABLE)

clean:
	cmd /C "del /Q $(TEST_EXECUTABLE) 2>nul"
	cmd /C "del /Q $(TEST_EXECUTABLE) 2>nul"