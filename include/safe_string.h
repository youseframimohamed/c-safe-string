#ifndef SAFE_STRING_H
#define SAFE_STRING_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Status codes returned by the safe string operations.
 */
typedef enum
{
    SAFE_STRING_OK = 0,
    SAFE_STRING_ERROR_NULL_POINTER,
    SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY,
    SAFE_STRING_ERROR_INVALID_ARGUMENT,
    SAFE_STRING_ERROR_UNTERMINATED_STRING

} SafeStringStatus;

/*
 * Safely copy a source string into a destination buffer.
 *
 * Parameters:
 *   destination          - Pointer to the destination buffer.
 *   destination_capacity - Total destination buffer capacity,
 *                          including space for the null terminator.
 *   source               - Pointer to the source string.
 *   source_capacity      - Maximum number of source bytes to examine,
 *                          including the null terminator.
 *
 * Returns:
 *   SAFE_STRING_OK                       - Copy completed successfully.
 *   SAFE_STRING_ERROR_NULL_POINTER       - A required pointer is NULL.
 *   SAFE_STRING_ERROR_INVALID_ARGUMENT   - A capacity is zero.
 *   SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY - Destination is too small.
 *   SAFE_STRING_ERROR_UNTERMINATED_STRING - Source has no null terminator
 *                                           within its specified capacity.
 *
 * Notes:
 *   - Supports overlapping source and destination memory regions.
 *   - Leaves the destination unchanged if the operation fails.
 */
SafeStringStatus safe_copy(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_capacity
);

/*
 * Safely append a source string to an existing destination string.
 *
 * Parameters:
 *   destination          - Pointer to the destination string.
 *   destination_capacity - Total destination buffer capacity,
 *                          including space for the null terminator.
 *   source               - Pointer to the source string.
 *   source_capacity      - Maximum number of source bytes to examine,
 *                          including the null terminator.
 *
 * Returns:
 *   SAFE_STRING_OK                       - Concatenation completed successfully.
 *   SAFE_STRING_ERROR_NULL_POINTER       - A required pointer is NULL.
 *   SAFE_STRING_ERROR_INVALID_ARGUMENT   - A capacity is zero.
 *   SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY - Destination is too small.
 *   SAFE_STRING_ERROR_UNTERMINATED_STRING - Either string has no null
 *                                           terminator within its capacity.
 *
 * Notes:
 *   - Supports overlapping source and destination memory regions.
 *   - Leaves the destination unchanged if the operation fails.
 */
SafeStringStatus safe_concat(
    char *destination,
    size_t destination_capacity,
    const char *source,
    size_t source_capacity
);

/*
 * Calculate the length of a string within a specified capacity.
 *
 * Parameters:
 *   string          - Pointer to the string.
 *   string_capacity - Maximum number of bytes to examine,
 *                     including the null terminator.
 *   length          - Pointer to store the calculated string length.
 *
 * Returns:
 *   SAFE_STRING_OK                       - Length calculated successfully.
 *   SAFE_STRING_ERROR_NULL_POINTER       - A required pointer is NULL.
 *   SAFE_STRING_ERROR_INVALID_ARGUMENT   - Capacity is zero.
 *   SAFE_STRING_ERROR_UNTERMINATED_STRING - No null terminator was found
 *                                           within the specified capacity.
 *
 * Notes:
 *   - The output length is set to zero before the operation.
 *   - The output length is only updated with the calculated value on success.
 */
SafeStringStatus safe_length(
    const char *string,
    size_t string_capacity,
    size_t *length
);

/*
 * Remove leading and trailing whitespace from a string.
 *
 * Parameters:
 *   string          - Pointer to the string to modify.
 *   string_capacity - Total buffer capacity, including space for
 *                     the null terminator.
 *
 * Returns:
 *   SAFE_STRING_OK                       - Trimming completed successfully.
 *   SAFE_STRING_ERROR_NULL_POINTER       - The string pointer is NULL.
 *   SAFE_STRING_ERROR_INVALID_ARGUMENT   - Capacity is zero.
 *   SAFE_STRING_ERROR_UNTERMINATED_STRING - No null terminator was found
 *                                           within the specified capacity.
 *
 * Notes:
 *   - Modifies the string in place.
 *   - Preserves whitespace between non-whitespace characters.
 *   - Leaves the string unchanged if the operation fails.
 */
SafeStringStatus safe_trim(
    char *string,
    size_t string_capacity
);

#ifdef __cplusplus
}
#endif

#endif /* SAFE_STRING_H */