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

```text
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
```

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

## `strcpy` vs `strncpy`

The standard C functions `strcpy` and `strncpy` have important limitations when handling string buffers.

- **`strcpy`:** Copies a source string without checking the destination buffer capacity. If the destination is too small, this can result in a buffer overflow.
- **`strncpy`:** Limits the number of characters copied, but does not always guarantee null termination when the source length reaches or exceeds the specified limit.

C-Safe-String uses an explicit destination capacity and validates the source string before copying. This provides more predictable behaviour and helps prevent buffer overflows and unterminated strings.

## Requirements

- C99-compatible compiler.
- GCC.
- Make build utility.

For Windows development:
- MinGW GCC.
- `mingw32-make`.

## Building the Project

### Windows

Build the project:

```bash
mingw32-make
```

Run the tests:

```bash
mingw32-make test
```

### Linux

Compile the project:

```bash
gcc -Wall -Wextra -Werror -std=c99 -Iinclude src/safe_string.c tests/test_safe_string.c -o test_safe_string
```

Run the tests:

```bash
./test_safe_string
```

## Automated Testing

The project includes automated unit tests covering the four main operations.

| Test Group | Tests |
|---|---:|
| `safe_length` | 7 |
| `safe_copy` | 12 |
| `safe_concat` | 14 |
| `safe_trim` | 8 |
| **Total** | **41** |

All 41 tests pass successfully.

## Memory Safety Validation

The project was additionally tested using AddressSanitizer and UndefinedBehaviorSanitizer.

Validation environment:

- Ubuntu 24.04 LTS.
- GCC 13.3.0.
- AddressSanitizer.
- UndefinedBehaviorSanitizer.

Compilation command:

```bash
gcc -Wall -Wextra -Werror -std=c99 -g -O1 \
-fsanitize=address,undefined \
-fno-omit-frame-pointer \
-Iinclude src/safe_string.c tests/test_safe_string.c \
-o test_safe_string_sanitized
```

Run the sanitised test executable:

```bash
./test_safe_string_sanitized
```

**Validation results:**

- All 41 automated tests passed.
- No AddressSanitizer errors were reported.
- No UndefinedBehaviorSanitizer errors were reported.

## Development Environments

The project was successfully built and tested in the following environments:

| Environment | Compiler | Result |
|---|---|---|
| Windows 11 | MinGW GCC 6.3.0 | 41/41 tests passed |
| Ubuntu 24.04 (WSL2) | GCC 13.3.0 | 41/41 tests passed |

## Project Status

C-Safe-String is a completed learning project focused on defensive programming, bounded memory operations and software testing in C.

Further improvements may be introduced as part of continued development.

## Author

Yousef Rami

Computer Engineering and Embedded Systems
Benha University