#include "safe_string.h"
#include <string.h>
#include <ctype.h>

/*
 * C-Safe-String Library
 *
 * Implementation of memory-safe string handling operations.
 */

/*
 * Calculate the length of a string within a given capacity.
 */
SafeStringStatus safe_length(
    const char *string,
    size_t string_capacity,
    size_t *length
)
{
    if (length == NULL)
    {
        return SAFE_STRING_ERROR_NULL_POINTER;
    }

    *length = 0;

    if (string == NULL)
    {
        return SAFE_STRING_ERROR_NULL_POINTER;
    }

    if (string_capacity == 0)
    {
        return SAFE_STRING_ERROR_INVALID_ARGUMENT;
    }

    for (size_t i = 0; i < string_capacity; i++)
    {
        if (string[i] == '\0')
        {
            *length = i;
            return SAFE_STRING_OK;
        }
    }

    return SAFE_STRING_ERROR_UNTERMINATED_STRING;
}

/*
 * Safely copy a source string into a destination buffer.
 */
SafeStringStatus safe_copy(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_capacity
)
{
    if (destination == NULL || source == NULL)
    {
        return SAFE_STRING_ERROR_NULL_POINTER;
    }

    if (destination_capacity == 0 || source_capacity == 0)
    {
        return SAFE_STRING_ERROR_INVALID_ARGUMENT;
    }

    size_t source_length = 0;

    SafeStringStatus status =
        safe_length(source, source_capacity, &source_length);

    if (status != SAFE_STRING_OK)
    {
        return status;
    }

    if (source_length >= destination_capacity)
    {
        return SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY;
    }

    memmove(destination, source, source_length + 1);

    return SAFE_STRING_OK;
}

/*
 * Safely append a source string to a destination buffer.
 */
SafeStringStatus safe_concat(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_capacity
)
{
    if (destination == NULL || source == NULL)
    {
        return SAFE_STRING_ERROR_NULL_POINTER;
    }

    if (destination_capacity == 0 || source_capacity == 0)
    {
        return SAFE_STRING_ERROR_INVALID_ARGUMENT;
    }

    size_t destination_length = 0;
    size_t source_length = 0;

    SafeStringStatus status =
        safe_length(
            destination,
            destination_capacity,
            &destination_length
        );

    if (status != SAFE_STRING_OK)
    {
        return status;
    }

    status =
        safe_length(
            source,
            source_capacity,
            &source_length
        );

    if (status != SAFE_STRING_OK)
    {
        return status;
    }

    if (source_length >
        destination_capacity - destination_length - 1)
    {
        return SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY;
    }

    memmove(
        destination + destination_length,
        source,
        source_length + 1
    );

    return SAFE_STRING_OK;
}

/*
 * Remove leading and trailing whitespace from a string.
 */
SafeStringStatus safe_trim(
    char *string,
    size_t string_capacity
)
{
    if (string == NULL)
    {
        return SAFE_STRING_ERROR_NULL_POINTER;
    }

    if (string_capacity == 0)
    {
        return SAFE_STRING_ERROR_INVALID_ARGUMENT;
    }

    size_t length = 0;

    SafeStringStatus status =
        safe_length(string, string_capacity, &length);

    if (status != SAFE_STRING_OK)
    {
        return status;
    }

    size_t start = 0;

    while (start < length &&
           isspace((unsigned char)string[start]))
    {
        start++;
    }

    size_t end = length;

    while (end > start &&
           isspace((unsigned char)string[end - 1]))
    {
        end--;
    }

    size_t trimmed_length = end - start;

    memmove(
        string,
        string + start,
        trimmed_length
    );

    string[trimmed_length] = '\0';

    return SAFE_STRING_OK;
}