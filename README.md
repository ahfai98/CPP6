# C++ Module 06 — 42KL

> The four C++ cast operators: `static_cast`, `dynamic_cast`, `reinterpret_cast`, and `const_cast` — why they exist, when to use each, and what makes them safer than C-style casts.

## Overview

In C, casting is done with a single `(type)expression` syntax that can do anything: convert between numeric types, reinterpret raw memory, remove `const` — all silently, with no indication of intent. This makes C casts dangerous: a cast that *looks* safe might silently truncate a value or produce undefined behaviour.

C++ replaces this with four distinct, explicit cast operators. Each one does exactly one thing, which makes the programmer's intent clear and enables the compiler to reject casts that are statically unsafe. Module 06 introduces each operator through a focused exercise that demonstrates its specific use case.

## The Challenge

- `ex00` requires parsing a string literal and converting it to all four C++ fundamental scalar types (`char`, `int`, `float`, `double`), handling special values (`nan`, `+inf`, non-displayable characters) and printing them with explicit notation
- `ex01` requires serialising a pointer to an integer and deserialising it back — demonstrating low-level memory address manipulation
- `ex02` requires identifying the concrete runtime type of an object through a base class pointer — demonstrating RTTI and `dynamic_cast`

## Concepts Introduced

- **`static_cast`**: compile-time checked conversions between related types (numeric conversions, base↔derived when type is known at compile time). Does not involve RTTI.
- **`dynamic_cast`**: runtime-checked downcast through a class hierarchy using RTTI. Returns `nullptr` (for pointers) or throws `std::bad_cast` (for references) if the actual type is wrong. Requires at least one `virtual` function in the hierarchy.
- **`reinterpret_cast`**: low-level bit reinterpretation — treats the bits of one type as another. No safety checks. Used for pointer↔integer conversions and platform-level interop.
- **`const_cast`**: adds or removes the `const` qualifier. The only cast that can do this. Intended for interfacing with legacy APIs that lack `const` correctness.
- **RTTI (Run-Time Type Information)**: the mechanism that lets C++ track the actual type of a polymorphic object. Required for `dynamic_cast` and `typeid`.
- **Special floating-point values**: `std::numeric_limits<float>::quiet_NaN()`, `std::numeric_limits<float>::infinity()`, how to detect and print them

## Learning Outcomes

After completing this module you will have:
- Understood why C-style casts are considered bad practice in C++
- Learned the precise use case for each of the four C++ cast operators
- Implemented a robust scalar type converter with full edge-case handling
- Used `reinterpret_cast` safely for pointer serialisation
- Understood RTTI and used `dynamic_cast` to identify runtime types
- Gained a mental model for when "is this cast safe?" means "safe at compile time" vs "safe at runtime"

## Exercises

### ex00 — ScalarConverter

`ScalarConverter::convert(str)` takes a string literal and prints its representation as `char`, `int`, `float`, and `double`. Handles:
- Integer literals: `"42"`, `"-7"`
- Float literals: `"42.0f"`, `"-4.2f"`, `"nanf"`, `"+inff"`
- Double literals: `"42.0"`, `"nan"`, `"-inf"`
- Non-displayable characters (print `Non displayable` for `char`)
- Out-of-range values (print `impossible` for types that can't represent the value)

```bash
./scalar 42
# char: '*'
# int: 42
# float: 42.0f
# double: 42.0

./scalar nanf
# char: impossible
# int: impossible
# float: nanf
# double: nan
```

### ex01 — Serializer

`Serializer::serialize(Data*)` → `uintptr_t`: converts a pointer to an unsigned integer using `reinterpret_cast`.  
`Serializer::deserialize(uintptr_t)` → `Data*`: converts it back.  
Verified by confirming the deserialized pointer compares equal to the original and its fields are unchanged.

### ex02 — Identify real type

`generate()` randomly creates an instance of `A`, `B`, or `C` (all subclasses of `Base`) and returns a `Base*`. `identify(Base*)` uses `dynamic_cast` to determine and print the actual type. `identify(Base&)` does the same using reference casting (which throws `std::bad_cast` on failure rather than returning null).

## How to Build

```bash
cd ex00 && make && ./scalar 0
cd ex00 && make && ./scalar nan
cd ex01 && make && ./serializer
cd ex02 && make && ./identify
```
