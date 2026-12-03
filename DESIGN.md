# C-Safe-String — Software Design

## 1. Design Overview

C-Safe-String is designed as a lightweight string handling library written in C.

The primary design objective is to provide predictable string operations whilst reducing common memory safety risks.

The library follows a defensive programming approach, with explicit buffer capacities and consistent error reporting.

## 2. Design Principles

The library follows these principles:

- **Memory Safety:** All read and write operations must respect buffer boundaries.
- **Explicit Capacity:** Buffer sizes must be provided explicitly.
- **Null Termination:** Valid C strings must contain a null terminator within their permitted boundaries.
- **Defensive Programming:** Functions must validate their arguments before performing operations.
- **Predictable Behaviour:** Functions must return clearly defined status codes.
- **Simplicity:** The library avoids unnecessary complexity and dynamic memory allocation.

## 3. Project Architecture

The project is organised into three main components:

### 3.1 Public Interface

File: `include/safe_string.h`

Defines:
- Public function declarations.
- Status codes.
- Required standard library types.

### 3.2 Implementation

File: `src/safe_string.c`

Contains the implementation of the four string operations:
- `safe_copy()`
- `safe_concat()`
- `safe_length()`
- `safe_trim()`

### 3.3 Testing

File: `tests/test_safe_string.c`

Contains automated tests covering:
- Normal string operations.
- Empty strings.
- NULL pointers.
- Insufficient buffer capacity.
- Invalid arguments.
- Buffer boundary conditions.
- Overlapping memory regions.

## 4. API Design

### 4.1 Safe Copy

`safe_copy()`

Copies a source string into a destination buffer.

The function must:
- Validate the source and destination pointers.
- Check the source string within its permitted capacity.
- Ensure sufficient destination capacity.
- Preserve null termination.
- Handle overlapping source and destination memory regions safely.

### 4.2 Safe Concatenation

`safe_concat()`

Appends a source string to an existing destination string.

The function must:
- Validate both pointers.
- Verify that both strings are properly null-terminated within their respective capacities.
- Calculate the available destination capacity.
- Prevent writes beyond the destination buffer.
- Handle overlapping source and destination memory regions safely.

### 4.3 Safe Length

`safe_length()`

Calculates the length of a string.

The function must:
- Validate the input string and output pointer.
- Search for the null terminator within the specified capacity.
- Return the calculated length through the output parameter.
- Report an error if the string is not null-terminated within the specified capacity.

### 4.4 Safe Trim

`safe_trim()`

Removes leading and trailing whitespace from a string.

The function must:
- Validate the input pointer.
- Respect the specified buffer capacity.
- Modify the string in place.
- Preserve null termination.
- Remove whitespace from both ends without changing internal whitespace.

## 5. Memory Safety Strategy

The library uses the following memory safety measures:

- Explicit buffer capacity checks.
- Pointer validation.
- Bounded string scanning.
- Correct null termination.
- Prevention of out-of-bounds memory access.
- Safe handling of overlapping memory regions.
- No unnecessary dynamic memory allocation.

## 6. Error Handling

All public functions return a `SafeStringStatus` value.

The available status codes are:

| Status Code | Description |
|---|---|
| `SAFE_STRING_OK` | Operation completed successfully. |
| `SAFE_STRING_ERROR_NULL_POINTER` | A required pointer is NULL. |
| `SAFE_STRING_ERROR_INSUFFICIENT_CAPACITY` | The destination buffer is too small. |
| `SAFE_STRING_ERROR_INVALID_ARGUMENT` | An argument is invalid. |
| `SAFE_STRING_ERROR_UNTERMINATED_STRING` | A string is not null-terminated within its specified capacity. |

Failed string modification operations must not partially modify the destination string.

## 7. Technical Decisions

- Programming Language: C
- C Standard: C99
- Compiler: GCC
- Build System: Makefile
- Testing Approach: Automated unit testing
- Version Control: Git

## 8. Design Scope

The initial version focuses on four fundamental string operations.

The design prioritises memory safety, predictable behaviour, portability and maintainability.

Future extensions may introduce additional string operations once the core implementation has been thoroughly tested.