# Chapter 4 — Fundamental Data Types

---

## 4.1 Introduction to Fundamental Data Types

### What is a data type?

A data type tells C++ what kind of value a variable stores and how that value should be interpreted.

For example:

```cpp
int age{ 19 };
double height{ 5.9 };
char grade{ 'A' };
bool isStudent{ true };
```

Each variable stores a different kind of information.

### Why do we need data types?

Computers store information in binary.

Everything in memory is represented using bits (0s and 1s).

A data type tells the compiler how to interpret those bits.

For example, the bit pattern:

```text
01000001
```

Could represent the number `65` or the character `'A'`, depending on how it is interpreted.

### Bits and Bytes

- **Bit:** Smallest unit of information. Can be `0` or `1`.
- **Byte:** A unit of memory. On modern mainstream computers, one byte is 8 bits.
- **Memory address:** Identifies a location in memory.

Since 1 byte contains 8 bits, it can represent:

\[
2^8 = 256
\]

different combinations.

### Fundamental data types in C++

| Category | Data types | Purpose |
|---|---|---|
| Integer | `short`, `int`, `long`, `long long` | Whole numbers |
| Floating point | `float`, `double`, `long double` | Decimal numbers |
| Boolean | `bool` | True or false |
| Character | `char`, `wchar_t`, `char8_t`, `char16_t`, `char32_t` | Character values |
| Void | `void` | No value / no type |

C++ also has compound types, which we will study in later chapters.

### Example

```cpp
int number{ 100 };
double price{ 99.99 };
bool isAlive{ true };
char symbol{ 'X' };
```

**Remember:** Choosing the correct data type helps determine the memory requirements, range, and operations available for a value.

---

## 4.2 Void

`void` represents the absence of a type.

It is commonly used when a function does not return a value.

### Example

```cpp
#include <iostream>

void greet()
{
    std::cout << "Hello!\n";
}

int main()
{
    greet();

    return 0;
}
```

Here:

```cpp
void greet()
```

means the function does not return a value.

### Difference between void and int

```cpp
int getNumber()
{
    return 10;
}
```

This function returns an integer.

```cpp
void displayMessage()
{
    std::cout << "Hello\n";
}
```

This function returns nothing.

### Important points

- `void` means no type.
- A `void` function cannot return a value.
- You cannot create an ordinary object of type `void`.

---

## 4.3 Object Sizes and the sizeof Operator

Different data types require different amounts of memory.

The `sizeof` operator tells us how much memory an object or type occupies, measured in bytes.

### Syntax

```cpp
sizeof(type)
```

or

```cpp
sizeof(variable)
```

### Example

```cpp
#include <iostream>

int main()
{
    std::cout << sizeof(int) << '\n';
    std::cout << sizeof(double) << '\n';
    std::cout << sizeof(char) << '\n';
    std::cout << sizeof(bool) << '\n';

    return 0;
}
```

The exact output can depend on the implementation.

On a typical modern 64-bit GCC system, the output is commonly:

```text
4
8
1
1
```

### Common sizes

| Data type | Common size |
|---|---:|
| `char` | 1 byte |
| `bool` | 1 byte |
| `short` | 2 bytes |
| `int` | 4 bytes |
| `long` | 4 or 8 bytes |
| `long long` | 8 bytes |
| `float` | 4 bytes |
| `double` | 8 bytes |
| `long double` | Platform-dependent |

These are common sizes, not universal guarantees for every type.

### Important rules

- `sizeof(char)` is always 1.
- `sizeof` returns a value of type `std::size_t`.
- The size of a type can vary between systems.
- Larger sizes often allow a type to represent a larger range or more precision, but this depends on the type.

### Check sizes on your own computer

```cpp
#include <iostream>

int main()
{
    std::cout << "char: " << sizeof(char) << " bytes\n";
    std::cout << "short: " << sizeof(short) << " bytes\n";
    std::cout << "int: " << sizeof(int) << " bytes\n";
    std::cout << "long: " << sizeof(long) << " bytes\n";
    std::cout << "long long: " << sizeof(long long) << " bytes\n";

    return 0;
}
```

Try running this in CLion.

---

## 4.4 Signed Integers

An integer stores a whole number without a fractional part.

Examples:

```cpp
int age{ 19 };
int temperature{ -5 };
int score{ 100 };
```

By default, the standard integer types `short`, `int`, `long`, and `long long` are signed.

A signed integer can represent:

- Positive numbers.
- Negative numbers.
- Zero.

### Different signed integer types

```cpp
signed short a{ 100 };
signed int b{ 1000 };
signed long c{ 100000 };
signed long long d{ 1000000 };
```

You can also omit `signed`:

```cpp
short a{ 100 };
int b{ 1000 };
long c{ 100000 };
long long d{ 1000000 };
```

### Integer ranges

The range depends on the number of bits used.

For a typical signed integer representation using \(n\) bits:

\[
-2^{n-1} \text{ to } 2^{n-1}-1
\]

For example, a 32-bit signed integer has the range:

\[
-2^{31} \text{ to } 2^{31}-1
\]

That is:

```text
-2,147,483,648 to 2,147,483,647
```

### What is integer overflow?

Integer overflow happens when an arithmetic operation produces a value outside the representable range of the type.

For signed integers, overflow has undefined behavior in C++.

Example:

```cpp
#include <iostream>
#include <limits>

int main()
{
    int number{ std::numeric_limits<int>::max() };

    std::cout << number << '\n';

    // Do not attempt number + 1:
    // signed integer overflow is undefined behavior.

    return 0;
}
```

`std::numeric_limits<int>::max()` gives the maximum representable `int` value.

### Integer division

When two integers are divided, the fractional part is discarded.

Example:

```cpp
#include <iostream>

int main()
{
    int result{ 7 / 2 };

    std::cout << result << '\n';

    return 0;
}
```

Output:

```text
3
```

The result is `3`, not `3.5`.

To get a fractional result, use floating-point values:

```cpp
double result{ 7.0 / 2.0 };
```

Output:

```text
3.5
```

---

## 4.5 Unsigned Integers and Why to Avoid Them

An unsigned integer can represent only non-negative values.

It cannot represent negative numbers.

### Example

```cpp
unsigned int score{ 100 };
unsigned int age{ 19 };
```

### Signed vs unsigned

| Signed integer | Unsigned integer |
|---|---|
| Can store negative numbers | Cannot store negative numbers |
| Can store zero | Can store zero |
| Can store positive numbers | Can store positive numbers |
| Uses a range including negative values | Uses a range starting at zero |

For a 32-bit integer:

**Signed:**

\[
-2^{31} \text{ to } 2^{31}-1
\]

**Unsigned:**

\[
0 \text{ to } 2^{32}-1
\]

### What happens when an unsigned integer goes below zero?

Unsigned arithmetic wraps around modulo \(2^N\), where \(N\) is the number of value bits.

Example:

```cpp
#include <iostream>

int main()
{
    unsigned int number{ 0 };

    --number;

    std::cout << number << '\n';

    return 0;
}
```

On a system with a 32-bit `unsigned int`, the output is:

```text
4294967295
```

It wraps around to the maximum unsigned value.

### Why should we avoid unsigned integers for ordinary calculations?

Consider:

```cpp
unsigned int health{ 10 };
unsigned int damage{ 20 };

unsigned int remainingHealth{ health - damage };
```

You might expect `-10`.

But unsigned arithmetic wraps around, producing a large positive number instead.

This can create bugs.

### When should unsigned integers be used?

They are useful in certain situations, such as:

- Bit manipulation.
- Bit masks.
- Low-level programming.
- APIs that specifically require unsigned values.

**General rule:** Prefer signed integers for ordinary mathematical calculations unless you have a specific reason to use unsigned integers.

---

## 4.6 Fixed-width Integers and size_t

Sometimes we want an integer type with a specific number of bits.

For this, C++ provides fixed-width integer types through `<cstdint>`.

### Fixed-width integer types

```cpp
#include <cstdint>
```

Common types:

| Type | Meaning |
|---|---|
| `std::int8_t` | Signed 8-bit integer |
| `std::int16_t` | Signed 16-bit integer |
| `std::int32_t` | Signed 32-bit integer |
| `std::int64_t` | Signed 64-bit integer |
| `std::uint8_t` | Unsigned 8-bit integer |
| `std::uint16_t` | Unsigned 16-bit integer |
| `std::uint32_t` | Unsigned 32-bit integer |
| `std::uint64_t` | Unsigned 64-bit integer |

### Example

```cpp
#include <iostream>
#include <cstdint>

int main()
{
    std::int32_t population{ 100000 };
    std::uint64_t largeNumber{ 1000000000ULL };

    std::cout << population << '\n';
    std::cout << largeNumber << '\n';

    return 0;
}
```

These exact-width types are provided when the implementation supports a type with the required width and representation.

### Fast and least integer types

C++ also provides types such as:

```cpp
std::int_fast32_t
std::int_least32_t
```

- `fast` means the implementation's fastest suitable type with at least the specified width.
- `least` means the smallest suitable type with at least the specified width.

### What is size_t?

`std::size_t` is an unsigned integer type used to represent sizes and object lengths.

It is commonly returned by `sizeof`.

### Example

```cpp
#include <iostream>
#include <cstddef>

int main()
{
    std::size_t size{ 100 };

    std::cout << size << '\n';

    return 0;
}
```

### Why is size_t important?

Consider:

```cpp
int numbers[5];

std::size_t length{ sizeof(numbers) / sizeof(numbers[0]) };
```

Here, `length` represents the number of elements in the array.

In modern C++, `std::size(numbers)` is another option for obtaining the number of elements in a built-in array.

### Important points

- `std::size_t` is unsigned.
- It is used for sizes and indexing in many standard library interfaces.
- Its width depends on the implementation.
- Be careful when mixing signed and unsigned values in comparisons and arithmetic.

---

## 4.7 Introduction to Scientific Notation

Scientific notation is a way of representing very large or very small numbers.

Instead of writing many zeros, we use powers of 10.

### Mathematical examples

```text
1,000,000 = 1 × 10^6

0.000001 = 1 × 10^-6
```

### Scientific notation in C++

C++ uses `e` or `E` to represent powers of 10 in floating-point literals.

Example:

```cpp
#include <iostream>

int main()
{
    double large{ 1.2e6 };
    double small{ 1.2e-6 };

    std::cout << large << '\n';
    std::cout << small << '\n';

    return 0;
}
```

The values are:

```text
1200000
0.0000012
```

### Understanding the notation

```cpp
1.2e6
```

Means:

\[
1.2 \times 10^6
\]

```cpp
1.2e-6
```

Means:

\[
1.2 \times 10^{-6}
\]

### When is it useful?

Scientific notation is useful when working with:

- Astronomy.
- Physics.
- Extremely large measurements.
- Extremely small measurements.
- Scientific calculations.

---

## 4.8 Floating Point Numbers

Floating-point types are used to represent numbers with fractional parts.

Examples:

```cpp
float temperature{ 36.5f };
double price{ 99.99 };
long double distance{ 12345.6789L };
```

### Three common floating-point types

| Type | Common size | Approximate decimal precision |
|---|---:|---:|
| `float` | 4 bytes | 6–7 significant digits |
| `double` | 8 bytes | 15–16 significant digits |
| `long double` | Platform-dependent | Platform-dependent |

These sizes and precision figures are typical, not universal guarantees.

### float

```cpp
float height{ 5.8f };
```

The `f` suffix indicates a `float` literal.

### double

```cpp
double weight{ 67.5 };
```

A floating-point literal without a suffix is normally a `double`.

### long double

```cpp
long double value{ 123.456L };
```

The `L` suffix indicates a `long double` literal.

### Floating-point precision

Floating-point numbers have limited precision.

For example:

```cpp
#include <iostream>

int main()
{
    double value{ 0.1 + 0.2 };

    std::cout << value << '\n';

    return 0;
}
```

You might expect:

```text
0.3
```

But you may see something similar to:

```text
0.30000000000000004
```

Why?

Many decimal fractions cannot be represented exactly in binary floating-point.

The computer stores the nearest representable value.

### Rounding errors

A rounding error occurs when a value cannot be represented exactly with the available precision.

This is normal in floating-point arithmetic.

### Avoid direct floating-point equality comparisons

Avoid relying on:

```cpp
if (a == b)
```

when `a` and `b` are floating-point values resulting from calculations.

Instead, compare their difference against a tolerance appropriate to the problem.

Example:

```cpp
#include <iostream>
#include <cmath>

int main()
{
    double a{ 0.1 + 0.2 };
    double b{ 0.3 };

    constexpr double epsilon{ 1e-10 };

    if (std::abs(a - b) < epsilon)
    {
        std::cout << "Approximately equal\n";
    }

    return 0;
}
```

### Which type should I use?

For most ordinary floating-point calculations, prefer `double`.

Use `float` when memory or performance requirements justify its lower precision.

---

## 4.9 Boolean Values

A Boolean represents one of two logical values:

- `true`
- `false`

The type used is `bool`.

### Example

```cpp
#include <iostream>

int main()
{
    bool isAlive{ true };
    bool isDead{ false };

    std::cout << isAlive << '\n';
    std::cout << isDead << '\n';

    return 0;
}
```

Output:

```text
1
0
```

By default, `std::cout` displays:

- `true` as `1`.
- `false` as `0`.

### Display true and false as words

Use `std::boolalpha`.

```cpp
#include <iostream>

int main()
{
    bool isAlive{ true };

    std::cout << std::boolalpha << isAlive << '\n';

    return 0;
}
```

Output:

```text
true
```

### Boolean expressions

Boolean values are often produced by comparisons.

```cpp
int age{ 19 };

bool isAdult{ age >= 18 };
```

Here, `isAdult` becomes `true`.

### Common comparison operators

| Operator | Meaning |
|---|---|
| `==` | Equal to |
| `!=` | Not equal to |
| `>` | Greater than |
| `<` | Less than |
| `>=` | Greater than or equal to |
| `<=` | Less than or equal to |

### Example

```cpp
#include <iostream>

int main()
{
    int health{ 100 };

    bool isHealthy{ health > 0 };

    std::cout << std::boolalpha << isHealthy << '\n';

    return 0;
}
```

Output:

```text
true
```

---

## 4.10 Introduction to if Statements

An `if` statement allows a program to make decisions.

It executes a block of code only when a condition is true.

### Syntax

```cpp
if (condition)
{
    // Code executes if condition is true
}
```

### Example

```cpp
#include <iostream>

int main()
{
    int age{ 19 };

    if (age >= 18)
    {
        std::cout << "You are an adult\n";
    }

    return 0;
}
```

Output:

```text
You are an adult
```

### if-else statement

Use `else` when you want an alternative block to execute if the condition is false.

```cpp
#include <iostream>

int main()
{
    int age{ 16 };

    if (age >= 18)
    {
        std::cout << "Adult\n";
    }
    else
    {
        std::cout << "Minor\n";
    }

    return 0;
}
```

Output:

```text
Minor
```

### else-if

You can check multiple conditions using `else if`.

```cpp
#include <iostream>

int main()
{
    int marks{ 85 };

    if (marks >= 90)
    {
        std::cout << "Grade A\n";
    }
    else if (marks >= 75)
    {
        std::cout << "Grade B\n";
    }
    else
    {
        std::cout << "Grade C\n";
    }

    return 0;
}
```

Output:

```text
Grade B
```

### Important points

- An `if` condition must be convertible to a Boolean value.
- If the condition is true, the associated block executes.
- If the condition is false, the associated block is skipped.
- `else` is optional.
- You can have multiple `else if` conditions.

We will study conditional logic in greater detail in later chapters.

---

## 4.11 Chars

The `char` data type is used to store a single character.

Examples:

```cpp
char grade{ 'A' };
char symbol{ '#' };
char digit{ '5' };
```

### Important: Single quotes vs double quotes

```cpp
char letter{ 'A' };
```

Single quotes represent a character literal.

```cpp
"A"
```

Double quotes represent a string literal.

These are different types.

### Example

```cpp
#include <iostream>

int main()
{
    char letter{ 'A' };

    std::cout << letter << '\n';

    return 0;
}
```

Output:

```text
A
```

### Characters and ASCII

Characters are represented using numeric character codes.

For example, in ASCII:

| Character | Decimal value |
|---|---:|
| `'A'` | 65 |
| `'B'` | 66 |
| `'C'` | 67 |
| `'a'` | 97 |
| `'0'` | 48 |

Example:

```cpp
#include <iostream>

int main()
{
    char letter{ 'A' };

    std::cout << static_cast<int>(letter) << '\n';

    return 0;
}
```

Output:

```text
65
```

### Character arithmetic

Since ordinary character literals have integer codes, arithmetic is possible.

```cpp
#include <iostream>

int main()
{
    char letter{ 'A' };

    letter = static_cast<char>(letter + 1);

    std::cout << letter << '\n';

    return 0;
}
```

Output:

```text
B
```

### Escape sequences

Some characters cannot be written directly or have special meanings.

We use escape sequences.

| Escape sequence | Meaning |
|---|---|
| `\n` | Newline |
| `\t` | Tab |
| `\\` | Backslash |
| `\'` | Single quote |
| `\"` | Double quote |
| `\0` | Null character |

Example:

```cpp
#include <iostream>

int main()
{
    std::cout << "Hello\nWorld\n";

    return 0;
}
```

Output:

```text
Hello
World
```

### Other character types

C++ also provides:

- `wchar_t`
- `char8_t` (C++20)
- `char16_t`
- `char32_t`

These support different character encoding and character representation needs.

For ordinary ASCII-compatible character examples, `char` is sufficient.

---

## 4.12 Introduction to Type Conversion and static_cast

Type conversion means changing a value from one data type to another.

For example:

```cpp
int number{ 10 };
double decimal{ number };
```

Here, the integer value is converted to a `double`.

### 1. Implicit conversion

An implicit conversion happens automatically.

Example:

```cpp
#include <iostream>

int main()
{
    int number{ 10 };

    double result{ number };

    std::cout << result << '\n';

    return 0;
}
```

Output:

```text
10
```

The integer `10` is automatically converted to `10.0`.

### 2. Narrowing conversion

A narrowing conversion may lose information.

Example:

```cpp
int number{ 3.14 };
```

This is ill-formed because list initialization prevents this narrowing conversion.

You can explicitly convert:

```cpp
int number{ static_cast<int>(3.14) };
```

Result:

```text
3
```

The fractional part is discarded.

### 3. Explicit conversion using static_cast

`static_cast` is used when you want to explicitly convert a value to another type.

### Syntax

```cpp
static_cast<targetType>(value)
```

### Example 1 — int to double

```cpp
#include <iostream>

int main()
{
    int number{ 10 };

    double result{ static_cast<double>(number) };

    std::cout << result << '\n';

    return 0;
}
```

Output:

```text
10
```

### Example 2 — double to int

```cpp
#include <iostream>

int main()
{
    double price{ 99.99 };

    int roundedDown{ static_cast<int>(price) };

    std::cout << roundedDown << '\n';

    return 0;
}
```

Output:

```text
99
```

Note that this conversion truncates the fractional part; it does not round to the nearest integer.

### Example 3 — Integer division problem

Consider:

```cpp
int a{ 7 };
int b{ 2 };

double result{ a / b };
```

You might expect `3.5`.

But the result is:

```text
3
```

Why?

Because `a` and `b` are both integers.

The division happens first using integer division. Only afterward is the result converted to `double`.

### Correct approach

```cpp
double result{ static_cast<double>(a) / b };
```

Now the result is:

```text
3.5
```

The conversion happens before division.

### Important points

- Implicit conversion happens automatically.
- Explicit conversion is requested by the programmer.
- `static_cast` makes conversions clear.
- Some conversions can lose information.
- Integer division discards the fractional part.
- `static_cast` does not make an otherwise invalid conversion safe.

---
