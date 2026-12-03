# C-Safe-String

A lightweight C99 library for safer and more predictable string manipulation.

C-Safe-String provides a collection of bounded string operations designed to reduce common memory safety risks through explicit buffer capacity management, input validation and defensive programming.

## Key Features

- Bounded string length calculation.
- Capacity-aware string copying.
- Safe string concatenation.
- In-place whitespace trimming.
- Explicit buffer boundary validation.
- NULL pointer and invalid argument handling.
- Unterminated string detection.
- Overlapping memory region support.
- Consistent error reporting through status codes.
- Automated unit testing.

## Project Structure

    C-Safe-String/
    |
    |-- include/
    |   |-- safe_string.h
    |
    |-- src/
    |   |-- safe_string.c
    |
    |-- tests/
    |   |-- test_safe_string.c
    |
    |-- README.md
    |-- DESIGN.md
    |-- REQUIREMENTS.md
    |-- Makefile
    |-- .gitignore

## API Reference

| Function | Description |
|---|---|
| `safe_length()` | Calculates string length within a specified buffer capacity. |
| `safe_copy()` | Copies a source string into a destination buffer with capacity validation. |
| `safe_concat()` | Appends a source string to an existing destination string. |
| `safe_trim()` | Removes leading and trailing whitespace in place. |

All operations return a `SafeStringStatus` value to indicate the result.

## Error Handling

The library uses the `SafeStringStatus` enumeration for consistent error reporting.

| Status | Description |
|---|---|
| `SAFE_STRING_OK` | Operation completed successfully. |
| `SAFE_STRING_ERROR_NULL_POINTER` | A required pointer is NULL. |
| `SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY` | The available destination capacity is insufficient. |
| `SAFE_STRING_ERROR_INVALID_ARGUMENT` | An argument does not satisfy the function requirements. |
| `SAFE_STRING_ERROR_UNTERMINATED_STRING` | No null terminator was found within the specified capacity. |

The implementation validates inputs before modifying destination data, helping ensure predictable behaviour when an operation fails.

## Design Principles

- **Explicit Capacity Management:** Buffer capacities are supplied to string operations rather than assumed.
- **Boundary Validation:** Operations check available capacity before accessing or modifying buffers.
- **Overlap Handling:** Memory operations account for overlapping memory regions.
- **Consistent Error Reporting:** Functions return explicit status codes.
- **Predictable Failure Behaviour:** Invalid operations are validated before destination data is modified.

## Requirements

- Windows operating system.
- GCC compiler through MinGW.
- `mingw32-make`.
- C99-compatible compiler.

## Building the Project

Clone the repository:

```bash
git clone https://github.com/youseframimohamed/c-safe-string.git
cd c-safe-string