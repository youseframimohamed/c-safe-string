```c
#ifndef SAFE_STRING_H
#define SAFE_STRING_H

#include <stddef.h>

/*
 * Status codes returned by the safe string operations.
 */
typedef enum
{
    SAFE_STRING_OK,
    SAFE_STRING_ERROR_NULL_POINTER,
    SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY,
    SAFE_STRING_ERROR_INVALID_ARGUMENT,
    SAFE_STRING_ERROR_UNTERMINATED_STRING

} SafeStringStatus;

/*
 * Safely copy a source string into a destination buffer.
 */
SafeStringStatus safe_copy(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_capacity
);

/*
 * Safely append a source string to a destination buffer.
 */
SafeStringStatus safe_concat(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_capacity
);

/*
 * Calculate the length of a string within a given capacity.
 */
SafeStringStatus safe_length(
    const char *string,
    size_t string_capacity,
    size_t *length
);

/*
 * Remove leading and trailing whitespace from a string.
 */
SafeStringStatus safe_trim(
    char *string,
    size_t string_capacity
);

#endif
```
