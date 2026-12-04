#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "safe_string.h"

/*
 * C-Safe-String Library
 *
 * Unit tests for memory-safe string operations.
 */

/* ================= SAFE_LENGTH TESTS ================= */

void test_safe_length_normal_string(void)
{
    size_t length = 0;

    SafeStringStatus status =
        safe_length("Hello", sizeof("Hello"), &length);

    assert(status == SAFE_STRING_OK);
    assert(length == 5);
}

void test_safe_length_empty_string(void)
{
    size_t length = 10;

    SafeStringStatus status =
        safe_length("", sizeof(""), &length);

    assert(status == SAFE_STRING_OK);
    assert(length == 0);
}

void test_safe_length_null_string(void)
{
    size_t length = 10;

    SafeStringStatus status =
        safe_length(NULL, 5, &length);

    assert(status == SAFE_STRING_ERROR_NULL_POINTER);
    assert(length == 0);
}

void test_safe_length_null_output(void)
{
    SafeStringStatus status =
        safe_length("Hello", sizeof("Hello"), NULL);

    assert(status == SAFE_STRING_ERROR_NULL_POINTER);
}

void test_safe_length_zero_capacity(void)
{
    size_t length = 10;

    SafeStringStatus status =
        safe_length("Hello", 0, &length);

    assert(status == SAFE_STRING_ERROR_INVALID_ARGUMENT);
    assert(length == 0);
}

void test_safe_length_unterminated_string(void)
{
    char text[] = {'H', 'i'};
    size_t length = 10;

    SafeStringStatus status =
        safe_length(text, sizeof(text), &length);

    assert(status == SAFE_STRING_ERROR_UNTERMINATED_STRING);
    assert(length == 0);
}

/* ================= SAFE_COPY TESTS ================= */

void test_safe_copy_normal_string(void)
{
    char destination[10];

    SafeStringStatus status =
        safe_copy(destination, sizeof(destination),
                  "Hello", sizeof("Hello"));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(destination, "Hello") == 0);
}

void test_safe_copy_empty_string(void)
{
    char destination[10] = "Hello";

    SafeStringStatus status =
        safe_copy(destination, sizeof(destination), "", sizeof(""));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(destination, "") == 0);
}

void test_safe_copy_null_destination(void)
{
    SafeStringStatus status =
        safe_copy(NULL, 10, "Hello", sizeof("Hello"));

    assert(status == SAFE_STRING_ERROR_NULL_POINTER);
}

void test_safe_copy_null_source(void)
{
    char destination[10] = "Hello";

    SafeStringStatus status =
        safe_copy(destination, sizeof(destination), NULL, 5);

    assert(status == SAFE_STRING_ERROR_NULL_POINTER);
    assert(strcmp(destination, "Hello") == 0);
}

void test_safe_copy_zero_destination_capacity(void)
{
    char destination[10] = "Hello";

    SafeStringStatus status =
        safe_copy(destination, 0, "World", sizeof("World"));

    assert(status == SAFE_STRING_ERROR_INVALID_ARGUMENT);
    assert(strcmp(destination, "Hello") == 0);
}

void test_safe_copy_zero_source_capacity(void)
{
    char destination[10] = "Hello";

    SafeStringStatus status =
        safe_copy(destination, sizeof(destination), "World", 0);

    assert(status == SAFE_STRING_ERROR_INVALID_ARGUMENT);
    assert(strcmp(destination, "Hello") == 0);
}

void test_safe_copy_unterminated_source(void)
{
    char destination[10] = "Hello";
    char source[] = {'W', 'o', 'r', 'l', 'd'};

    SafeStringStatus status =
        safe_copy(destination, sizeof(destination),
                  source, sizeof(source));

    assert(status == SAFE_STRING_ERROR_UNTERMINATED_STRING);
    assert(strcmp(destination, "Hello") == 0);
}

void test_safe_copy_insufficient_capacity(void)
{
    char destination[5] = "Test";

    SafeStringStatus status =
        safe_copy(destination, sizeof(destination),
                  "Hello", sizeof("Hello"));

    assert(status == SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY);
    assert(strcmp(destination, "Test") == 0);
}

/* Test: Copy a string between overlapping memory regions. */
void test_safe_copy_overlapping_source(void)
{
    char buffer[20] = "Hello";

    SafeStringStatus status =
        safe_copy(buffer + 1, sizeof(buffer) - 1,
                  buffer, sizeof(buffer));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(buffer + 1, "Hello") == 0);
}

/* Test: Copy using the exact required destination capacity. */
void test_safe_copy_exact_capacity(void)
{
    char destination[6];

    SafeStringStatus status =
        safe_copy(destination, sizeof(destination),
                  "Hello", sizeof("Hello"));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(destination, "Hello") == 0);
}

/* ================= SAFE_CONCAT TESTS ================= */

/* Test: Append a normal string. */
void test_safe_concat_normal_strings(void)
{
    char destination[20] = "Hello";
    const char source[] = " World";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination),
                    source, sizeof(source));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(destination, "Hello World") == 0);
}

/* Test: Append an empty source string. */
void test_safe_concat_empty_source(void)
{
    char destination[20] = "Hello";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination),
                    "", sizeof(""));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(destination, "Hello") == 0);
}

/* Test: Append to an empty destination string. */
void test_safe_concat_empty_destination(void)
{
    char destination[20] = "";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination),
                    "Hello", sizeof("Hello"));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(destination, "Hello") == 0);
}

/* Test: Handle null destination pointer. */
void test_safe_concat_null_destination(void)
{
    SafeStringStatus status =
        safe_concat(NULL, 20, "World", sizeof("World"));

    assert(status == SAFE_STRING_ERROR_NULL_POINTER);
}

/* Test: Handle null source pointer. */
void test_safe_concat_null_source(void)
{
    char destination[20] = "Hello";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination), NULL, 5);

    assert(status == SAFE_STRING_ERROR_NULL_POINTER);
    assert(strcmp(destination, "Hello") == 0);
}

/* Test: Handle zero destination capacity. */
void test_safe_concat_zero_destination_capacity(void)
{
    char destination[20] = "Hello";

    SafeStringStatus status =
        safe_concat(destination, 0, "World", sizeof("World"));

    assert(status == SAFE_STRING_ERROR_INVALID_ARGUMENT);
    assert(strcmp(destination, "Hello") == 0);
}

/* Test: Handle zero source capacity. */
void test_safe_concat_zero_source_capacity(void)
{
    char destination[20] = "Hello";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination), "World", 0);

    assert(status == SAFE_STRING_ERROR_INVALID_ARGUMENT);
    assert(strcmp(destination, "Hello") == 0);
}

/* Test: Detect an unterminated destination string. */
void test_safe_concat_unterminated_destination(void)
{
    char destination[] = {'H', 'e', 'l', 'l', 'o'};
    const char source[] = " World";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination),
                    source, sizeof(source));

    assert(status == SAFE_STRING_ERROR_UNTERMINATED_STRING);
}

/* Test: Ensure destination remains unchanged after failure. */
void test_safe_concat_unterminated_destination_unchanged(void)
{
    char destination[] = {'H', 'e', 'l', 'l', 'o'};
    const char original[] = {'H', 'e', 'l', 'l', 'o'};
    const char source[] = " World";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination),
                    source, sizeof(source));

    assert(status == SAFE_STRING_ERROR_UNTERMINATED_STRING);
    assert(memcmp(destination, original, sizeof(destination)) == 0);
}

/* Test: Detect an unterminated source string. */
void test_safe_concat_unterminated_source(void)
{
    char destination[20] = "Hello";
    char source[] = {'W', 'o', 'r', 'l', 'd'};

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination),
                    source, sizeof(source));

    assert(status == SAFE_STRING_ERROR_UNTERMINATED_STRING);
    assert(strcmp(destination, "Hello") == 0);
}

/* Test: Handle insufficient destination capacity. */
void test_safe_concat_insufficient_capacity(void)
{
    char destination[10] = "Hello";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination),
                    " World", sizeof(" World"));

    assert(status == SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY);
    assert(strcmp(destination, "Hello") == 0);
}

/* Test: Append a string from an overlapping memory region. */
void test_safe_concat_overlapping_source(void)
{
    char buffer[20] = "Hello";

    SafeStringStatus status =
        safe_concat(buffer, sizeof(buffer),
                    buffer, sizeof(buffer));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(buffer, "HelloHello") == 0);
}

/* ================= SAFE_TRIM TESTS ================= */

/* Test: Remove leading and trailing whitespace. */
void test_safe_trim_normal_string(void)
{
    char text[] = "   Hello World   ";

    SafeStringStatus status =
        safe_trim(text, sizeof(text));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(text, "Hello World") == 0);
}

/* Test: Trim an empty string. */
void test_safe_trim_empty_string(void)
{
    char text[] = "";

    SafeStringStatus status =
        safe_trim(text, sizeof(text));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(text, "") == 0);
}

/* Test: Trim a string containing only whitespace. */
void test_safe_trim_whitespace_only(void)
{
    char text[] = "     ";

    SafeStringStatus status =
        safe_trim(text, sizeof(text));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(text, "") == 0);
}

/* Test: Preserve a string without surrounding whitespace. */
void test_safe_trim_no_whitespace(void)
{
    char text[] = "Hello";

    SafeStringStatus status =
        safe_trim(text, sizeof(text));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(text, "Hello") == 0);
}

/* Test: Handle a null pointer. */
void test_safe_trim_null_string(void)
{
    SafeStringStatus status =
        safe_trim(NULL, 10);

    assert(status == SAFE_STRING_ERROR_NULL_POINTER);
}

/* Test: Handle zero capacity. */
void test_safe_trim_zero_capacity(void)
{
    char text[] = "Hello";

    SafeStringStatus status =
        safe_trim(text, 0);

    assert(status == SAFE_STRING_ERROR_INVALID_ARGUMENT);
}

/* Test: Detect an unterminated string. */
void test_safe_trim_unterminated_string(void)
{
    char text[] = {'H', 'e', 'l', 'l', 'o'};

    SafeStringStatus status =
        safe_trim(text, sizeof(text));

    assert(status == SAFE_STRING_ERROR_UNTERMINATED_STRING);
}


/* Boundary: capacity equals string length (no room for '\0'). */
void test_safe_length_capacity_equals_length(void)
{
    size_t length = 10;

    SafeStringStatus status = safe_length("Hello", 5, &length);

    assert(status == SAFE_STRING_ERROR_UNTERMINATED_STRING);
    assert(length == 0);
}

/* Source capacity smaller than the actual string length. */
void test_safe_copy_source_capacity_too_small(void)
{
    char destination[10] = "Hello";

    SafeStringStatus status =
        safe_copy(destination, sizeof(destination), "World", 3);

    assert(status == SAFE_STRING_ERROR_UNTERMINATED_STRING);
    assert(strcmp(destination, "Hello") == 0);
}

/* A failed copy must not modify bytes beyond the declared destination capacity. */
void test_safe_copy_does_not_write_past_buffer(void)
{
    char buffer[8];
    memset(buffer, 'X', sizeof(buffer));

    SafeStringStatus status =
        safe_copy(buffer, 4, "Hello", sizeof("Hello"));

    assert(status == SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY);

    for (size_t i = 0; i < sizeof(buffer); i++)
    {
        assert(buffer[i] == 'X');
    }
}

/* Boundary: concatenation fills the destination buffer exactly. */
void test_safe_concat_exact_capacity(void)
{
    char destination[12] = "Hello";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination),
                    " World", sizeof(" World"));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(destination, "Hello World") == 0);
}

/* Boundary: concatenation exceeds the destination capacity by one byte. */
void test_safe_concat_one_byte_over(void)
{
    char destination[11] = "Hello";

    SafeStringStatus status =
        safe_concat(destination, sizeof(destination),
                    " World", sizeof(" World"));

    assert(status == SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY);
    assert(strcmp(destination, "Hello") == 0);
}

/* Trim tabs and newline characters as well as ordinary spaces. */
void test_safe_trim_tabs_and_newlines(void)
{
    char text[] = "\t\n Hello \r\n";

    SafeStringStatus status = safe_trim(text, sizeof(text));

    assert(status == SAFE_STRING_OK);
    assert(strcmp(text, "Hello") == 0);
}

/* ================= MAIN ================= */

int main(void)
{
    puts("Running safe_length tests...");

    test_safe_length_normal_string();
    test_safe_length_empty_string();
    test_safe_length_null_string();
    test_safe_length_null_output();
    test_safe_length_zero_capacity();
    test_safe_length_unterminated_string();
    test_safe_length_capacity_equals_length();

    puts("7 safe_length tests passed.");

    puts("\nRunning safe_copy tests...");

    test_safe_copy_normal_string();
    test_safe_copy_empty_string();
    test_safe_copy_null_destination();
    test_safe_copy_null_source();
    test_safe_copy_zero_destination_capacity();
    test_safe_copy_zero_source_capacity();
    test_safe_copy_unterminated_source();
    test_safe_copy_insufficient_capacity();
    test_safe_copy_overlapping_source();
    test_safe_copy_exact_capacity();
    test_safe_copy_source_capacity_too_small();
    test_safe_copy_does_not_write_past_buffer();

    puts("12 safe_copy tests passed.");

    puts("\nRunning safe_concat tests...");

    test_safe_concat_normal_strings();
    test_safe_concat_empty_source();
    test_safe_concat_empty_destination();
    test_safe_concat_null_destination();
    test_safe_concat_null_source();
    test_safe_concat_zero_destination_capacity();
    test_safe_concat_zero_source_capacity();
    test_safe_concat_unterminated_destination();
    test_safe_concat_unterminated_destination_unchanged();
    test_safe_concat_unterminated_source();
    test_safe_concat_insufficient_capacity();
    test_safe_concat_overlapping_source();
    test_safe_concat_exact_capacity();
    test_safe_concat_one_byte_over();

    puts("14 safe_concat tests passed.");

    puts("\nRunning safe_trim tests...");

    test_safe_trim_normal_string();
    test_safe_trim_empty_string();
    test_safe_trim_whitespace_only();
    test_safe_trim_no_whitespace();
    test_safe_trim_null_string();
    test_safe_trim_zero_capacity();
    test_safe_trim_unterminated_string();
    test_safe_trim_tabs_and_newlines();

    puts("8 safe_trim tests passed.");

    puts("\nAll 41 safe string tests passed successfully!");

    return 0;
}