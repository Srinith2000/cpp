# Chapter 5 — Constants and Strings

---

## 5.1 Constant Variables (Named Constants)

### What is a constant?

A constant is a value that cannot be changed after initialization.

In C++, we use the `const` keyword to create constant variables.

### Example

```cpp
#include <iostream>

int main()
{
    const int age{ 19 };

    std::cout << age << '\n';

    return 0;
}
```

Output:

```text
19
```

Trying to modify `age` produces a compilation error:

```cpp
const int age{ 19 };

age = 20; // Error: cannot modify a const variable
```

### Why use constants?

Imagine you are developing a game.

Your player starts with 100 health points.

```cpp
int maxHealth{ 100 };
```

If `maxHealth` should never change, it is better to declare it as:

```cpp
const int maxHealth{ 100 };
```

This prevents accidental modifications.

### Naming constants

A common convention is to use descriptive names.

```cpp
const int maxHealth{ 100 };
const double pi{ 3.14159 };
const int maxPlayers{ 4 };
```

### Const variables must be initialized

Incorrect:

```cpp
const int number; // Error
```

Correct:

```cpp
const int number{ 10 };
```

### Const with different data types

```cpp
const int age{ 19 };
const double pi{ 3.14159 };
const char grade{ 'A' };
const bool isAlive{ true };
```

### Why should variables be const by default?

If a variable does not need to change:

- Making it `const` prevents accidental modification.
- It communicates your intention.
- It makes code easier to understand.
- It gives the compiler more information about your program.

**Rule:** Prefer `const` whenever a variable does not need to be modified after initialization.

---

## 5.2 Literals

### What is a literal?

A literal is a fixed value written directly into your source code.

Examples:

```cpp
int age{ 19 };
double price{ 99.99 };
char grade{ 'A' };
bool isAlive{ true };
```

Here:

- `19` is an integer literal.
- `99.99` is a floating-point literal.
- `'A'` is a character literal.
- `true` is a Boolean literal.

### Types of literals

#### 1. Integer literals

```cpp
int a{ 10 };
int b{ -25 };
int c{ 1000 };
```

Integer literals can be written in different forms.

```cpp
int decimal{ 42 };
int binary{ 0b101010 };
int hexadecimal{ 0x2A };
int octal{ 052 };
```

All four represent the decimal value `42`.

#### 2. Floating-point literals

```cpp
double a{ 3.14 };
double b{ 10.5 };
double c{ 1.2e3 };
```

By default, floating-point literals are of type `double`.

You can use suffixes:

```cpp
float a{ 3.14f };
double b{ 3.14 };
long double c{ 3.14L };
```

| Suffix | Type |
|---|---|
| `f` or `F` | `float` |
| No suffix | `double` |
| `l` or `L` | `long double` |

#### 3. Character literals

Character literals use single quotes.

```cpp
char letter{ 'A' };
char symbol{ '#' };
char digit{ '5' };
```

#### 4. String literals

String literals use double quotes.

```cpp
"Hello World"
"C++ Programming"
```

Example:

```cpp
#include <iostream>

int main()
{
    std::cout << "Hello World\n";

    return 0;
}
```

A string literal is not an ordinary `std::string`. It is an array of characters with a terminating null character.

#### 5. Boolean literals

```cpp
bool a{ true };
bool b{ false };
```

The two Boolean literals are `true` and `false`.

### Literal suffixes

Some literals use suffixes to specify their types.

```cpp
unsigned int a{ 10U };
long b{ 10L };
long long c{ 10LL };
unsigned long long d{ 10ULL };
float e{ 3.14f };
```

### Important distinction

```cpp
const int age{ 19 };
```

- `age` is a variable.
- `19` is a literal.

A named constant is a variable whose value cannot be changed.

---

## 5.3 Numeral Systems (Decimal, Binary, Hexadecimal, and Octal)

Computers represent information using binary, but programmers commonly write numbers using decimal.

C++ supports several numeral systems.

### 1. Decimal (Base 10)

This is the normal number system we use daily.

It uses:

```text
0 1 2 3 4 5 6 7 8 9
```

Example:

```cpp
int number{ 42 };
```

### 2. Binary (Base 2)

Binary uses only two digits:

```text
0 and 1
```

In C++, binary integer literals start with `0b` or `0B`.

Example:

```cpp
int number{ 0b101010 };
```

This represents decimal `42`.

### Converting binary to decimal

Consider:

```text
1010
```

Each position represents a power of 2.

\[
1(2^3)+0(2^2)+1(2^1)+0(2^0)
\]

\[
=8+0+2+0
\]

\[
=10
\]

Therefore:

```text
1010 (binary) = 10 (decimal)
```

### 3. Hexadecimal (Base 16)

Hexadecimal uses 16 symbols:

```text
0 1 2 3 4 5 6 7 8 9 A B C D E F
```

The letters represent:

| Hexadecimal | Decimal |
|---|---:|
| A | 10 |
| B | 11 |
| C | 12 |
| D | 13 |
| E | 14 |
| F | 15 |

In C++, hexadecimal literals start with `0x` or `0X`.

Example:

```cpp
int number{ 0x2A };
```

This represents decimal `42`.

### Converting hexadecimal to decimal

Consider:

```text
2A
```

\[
2(16^1)+10(16^0)
\]

\[
=32+10
\]

\[
=42
\]

### 4. Octal (Base 8)

Octal uses digits from:

```text
0 to 7
```

In C++, an integer literal beginning with `0` is interpreted as octal.

Example:

```cpp
int number{ 052 };
```

Conversion:

\[
5(8^1)+2(8^0)
\]

\[
=40+2=42
\]

### Comparison

| System | Base | C++ example | Decimal value |
|---|---:|---|---:|
| Decimal | 10 | `42` | 42 |
| Binary | 2 | `0b101010` | 42 |
| Hexadecimal | 16 | `0x2A` | 42 |
| Octal | 8 | `052` | 42 |

### Printing numbers in different numeral systems

C++ provides stream manipulators.

```cpp
#include <iostream>

int main()
{
    int number{ 42 };

    std::cout << std::dec << number << '\n';
    std::cout << std::hex << number << '\n';
    std::cout << std::oct << number << '\n';

    return 0;
}
```

Output:

```text
42
2a
52
```

For binary output, C++20 provides `std::format` with the appropriate format specifier, or you can use `std::bitset`.

Example:

```cpp
#include <iostream>
#include <bitset>

int main()
{
    int number{ 42 };

    std::cout << std::bitset<8>(number) << '\n';

    return 0;
}
```

Output:

```text
00101010
```

### Why are these systems important?

- Binary is fundamental to computer hardware.
- Hexadecimal is commonly used for memory addresses, machine code, and bit patterns.
- Octal is used in some programming and permission representations.
- Decimal is convenient for ordinary human-readable numbers.

---

## 5.4 The As-if Rule and Compile-time Optimization

### What is optimization?

Optimization is the process of making a program more efficient without changing its observable behavior.

A compiler can optimize code while translating it into machine code.

### Compile-time vs runtime

**Compile-time:** The stage when the compiler processes your program.

**Runtime:** The stage when your compiled program executes.

### Example

```cpp
#include <iostream>

int main()
{
    int result{ 10 * 20 };

    std::cout << result << '\n';

    return 0;
}
```

The compiler can determine that `10 * 20` is `200` before the program runs.

It may generate code equivalent to:

```cpp
int result{ 200 };
```

This is an example of compile-time optimization.

### What is the as-if rule?

The as-if rule allows the compiler to make any transformation it wants, as long as the program's observable behavior remains the same according to the C++ rules.

For example, the compiler may:

- Calculate constant expressions early.
- Remove unnecessary operations.
- Simplify calculations.
- Eliminate code that has no observable effect.

### Example

```cpp
int calculate()
{
    return 10 * 20;
}
```

The compiler may replace the multiplication with the constant `200`.

### Important points

- Optimization does not change the program's required observable behavior.
- The compiler is free to choose how to implement the program.
- Optimization can happen during compilation.
- You do not need to manually optimize every simple calculation.

**Remember:** Write clear, correct code first. Let the compiler perform optimizations unless profiling shows that you need to improve something.

---

## 5.5 Constant Expressions

### What is a constant expression?

A constant expression is an expression that can be evaluated at compile time.

Examples:

```cpp
10
10 + 20
5 * 4
```

These expressions contain values that are known at compile time.

### Example

```cpp
constexpr int value{ 10 + 20 };
```

The expression `10 + 20` can be evaluated at compile time.

### Constant expression vs runtime expression

Consider:

```cpp
int getNumber()
{
    return 10;
}

int main()
{
    int x{ getNumber() };
}
```

The value returned by `getNumber()` is determined when the program executes.

It is not automatically a constant expression just because the function always returns `10`.

### Another example

```cpp
int main()
{
    int age{ 19 };

    const int nextAge{ age + 1 };

    return 0;
}
```

`nextAge` cannot be modified after initialization, but its value depends on `age`.

It is not necessarily a compile-time constant expression.

### Important distinction

A value can be constant without being known at compile time.

This is why `const` and `constexpr` are different.

---

## 5.6 Constexpr Variables

### What is constexpr?

`constexpr` tells the compiler that a variable must be initialized with a constant expression.

It is used when a value should be available at compile time.

### Example

```cpp
#include <iostream>

int main()
{
    constexpr int maxHealth{ 100 };
    constexpr int maxPlayers{ 4 };

    std::cout << maxHealth << '\n';
    std::cout << maxPlayers << '\n';

    return 0;
}
```

### const vs constexpr

| `const` | `constexpr` |
|---|---|
| Cannot be modified after initialization | Cannot be modified after initialization |
| Can be initialized using a runtime value | Must be initialized using a constant expression |
| Does not guarantee compile-time evaluation | Requires compile-time constant initialization |

### Example using const

```cpp
#include <iostream>

int getValue()
{
    return 100;
}

int main()
{
    const int value{ getValue() };

    std::cout << value << '\n';

    return 0;
}
```

This is valid because `const` variables can be initialized at runtime.

### Example using constexpr

```cpp
constexpr int value{ 100 };
```

This is valid because `100` is a constant expression.

But:

```cpp
int getValue()
{
    return 100;
}

// constexpr int value{ getValue() }; // Error
```

This is invalid because `getValue()` is not a `constexpr` function.

### Using constexpr in arrays

```cpp
#include <iostream>

int main()
{
    constexpr int size{ 5 };

    int numbers[size]{ 1, 2, 3, 4, 5 };

    for (int i{ 0 }; i < size; ++i)
    {
        std::cout << numbers[i] << '\n';
    }

    return 0;
}
```

The array size is known at compile time.

### When should I use constexpr?

Use it when:

- A value is known at compile time.
- You need a compile-time constant.
- You want to express that a value can never depend on runtime input.

Examples:

```cpp
constexpr double pi{ 3.141592653589793 };
constexpr int maxHealth{ 100 };
constexpr int maxPlayers{ 4 };
```

**Rule:** Prefer `constexpr` when a value can be computed at compile time. Otherwise, use `const` if it should not change.

---

## 5.7 Introduction to std::string

### What is a string?

A string is a sequence of characters.

Examples:

```text
Hello
C++
Programming
Srinith
```

In C++, we use `std::string` to store and manipulate text.

It is provided by the `<string>` header.

### Creating a string

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string name{ "Srinith" };

    std::cout << name << '\n';

    return 0;
}
```

Output:

```text
Srinith
```

### String initialization

```cpp
std::string firstName{ "Srinith" };
std::string message{ "Hello World" };
std::string emptyString{};
```

### Taking string input

We can use `std::cin`:

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string name{};

    std::cout << "Enter your name: ";
    std::cin >> name;

    std::cout << "Hello " << name << '\n';

    return 0;
}
```

However, `std::cin` stops reading at whitespace.

If you enter:

```text
Srinith Manas
```

Only `Srinith` will be stored.

### Using getline()

To read an entire line, use `std::getline()`.

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string name{};

    std::cout << "Enter your full name: ";
    std::getline(std::cin, name);

    std::cout << "Hello " << name << '\n';

    return 0;
}
```

Now the program can read spaces.

### String concatenation

Concatenation means joining strings together.

We use the `+` operator.

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string firstName{ "Srinith" };
    std::string lastName{ "Manas" };

    std::string fullName{ firstName + " " + lastName };

    std::cout << fullName << '\n';

    return 0;
}
```

Output:

```text
Srinith Manas
```

### Appending strings

We can use `+=` to append text.

```cpp
std::string message{ "Hello" };

message += " World";
```

Now `message` contains:

```text
Hello World
```

### Getting the length of a string

Use `.length()` or `.size()`.

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string message{ "Hello" };

    std::cout << message.length() << '\n';
    std::cout << message.size() << '\n';

    return 0;
}
```

Both return the number of characters stored in the string.

### Accessing individual characters

We can use indexing.

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string name{ "Hello" };

    std::cout << name[0] << '\n';
    std::cout << name[1] << '\n';

    return 0;
}
```

Output:

```text
H
e
```

Remember: indexing starts at zero.

### Modifying characters

```cpp
std::string name{ "Hello" };

name[0] = 'Y';

std::cout << name;
```

Output:

```text
Yello
```

### Important string operations

| Operation | Purpose |
|---|---|
| `str.length()` | Gets string length |
| `str.size()` | Gets string size |
| `str[index]` | Accesses a character |
| `str += "text"` | Appends text |
| `str1 + str2` | Joins strings |
| `std::getline()` | Reads an entire line |

### Why use std::string?

Unlike a fixed-size character array, `std::string` manages its own storage and can grow or shrink as needed.

This makes it convenient for ordinary text handling.

---

## 5.8 Introduction to std::string_view

### What is std::string_view?

`std::string_view` is a type that allows us to view an existing string without owning or copying its characters.

It was introduced in C++17.

It is available through:

```cpp
#include <string_view>
```

### Why do we need string_view?

Suppose we have a function that only needs to read a string.

One option is:

```cpp
#include <iostream>
#include <string>

void printName(std::string name)
{
    std::cout << name << '\n';
}
```

Here, the function receives a `std::string` by value.

That generally creates a copy of the string.

If we only need to read the text, copying may be unnecessary.

### Using std::string_view

```cpp
#include <iostream>
#include <string_view>

void printName(std::string_view name)
{
    std::cout << name << '\n';
}

int main()
{
    printName("Srinith");

    return 0;
}
```

`std::string_view` provides a lightweight view of the existing character data.

### std::string vs std::string_view

| std::string | std::string_view |
|---|---|
| Owns its character storage | Does not own the characters |
| Can modify its characters | Read-only view |
| Can manage its own memory | Does not manage the lifetime of viewed characters |
| Useful for storing and modifying text | Useful for reading existing text |

### Example using std::string

```cpp
std::string name{ "Srinith" };
```

The string owns its characters.

### Example using std::string_view

```cpp
std::string_view name{ "Srinith" };
```

The view refers to the characters in the string literal. It does not own them.

### Passing string_view to functions

```cpp
#include <iostream>
#include <string_view>

void greet(std::string_view name)
{
    std::cout << "Hello " << name << '\n';
}

int main()
{
    greet("Srinith");

    return 0;
}
```

This is useful when a function only needs to inspect text.

### Important: string_view does not own memory

This is one of the most important concepts in this chapter.

A `std::string_view` does not keep the original string alive.

If the original string is destroyed, the view may become invalid.

Example of a dangerous situation:

```cpp
#include <iostream>
#include <string>
#include <string_view>

std::string_view getName()
{
    std::string name{ "Srinith" };

    return name; // Dangerous!
}

int main()
{
    std::string_view name{ getName() };

    std::cout << name << '\n'; // Undefined behavior
}
```

Why?

1. `name` is created inside `getName()`.
2. The function returns a view referring to its characters.
3. The local `std::string` is destroyed when the function returns.
4. The returned view now refers to invalid storage.

**Rule:** Never return a `std::string_view` referring to a local string that will be destroyed.

### When should I use string_view?

Use it when:

- You only need to read text.
- You do not need to own the characters.
- The original character data is guaranteed to remain alive.

---

## 5.9 std::string_view (Part 2)

This lesson builds on the previous one and explains how to use `std::string_view` safely.

### 1. string_view can refer to different sources

It can refer to:

- A string literal.
- An existing `std::string`.
- Another valid character sequence.

Example:

```cpp
#include <iostream>
#include <string>
#include <string_view>

int main()
{
    std::string name{ "Srinith" };

    std::string_view view{ name };

    std::cout << view << '\n';

    return 0;
}
```

The view refers to the characters owned by `name`.

### 2. string_view does not modify the original string

A `std::string_view` is a read-only view.

```cpp
std::string name{ "Hello" };

std::string_view view{ name };

// view[0] = 'Y'; // Error
```

If you need to modify the actual string, use `std::string`.

### 3. Changing the original string can invalidate the view

Consider:

```cpp
#include <iostream>
#include <string>
#include <string_view>

int main()
{
    std::string name{ "Hello" };

    std::string_view view{ name };

    name = "A much longer string";

    // Do not assume view is still valid.

    return 0;
}
```

Modifying a `std::string` can invalidate views into its character storage, particularly when the string reallocates its storage.

The safest approach is to avoid using a view after operations that might invalidate the underlying string storage.

### 4. string_view has useful operations

```cpp
#include <iostream>
#include <string_view>

int main()
{
    std::string_view text{ "Hello World" };

    std::cout << text.size() << '\n';
    std::cout << text[0] << '\n';
    std::cout << text.substr(0, 5) << '\n';

    return 0;
}
```

Output:

```text
11
H
Hello
```

Some useful operations:

| Operation | Purpose |
|---|---|
| `.size()` | Gets the number of characters |
| `.length()` | Gets the number of characters |
| `[index]` | Accesses a character |
| `.substr()` | Creates another view of a substring |
| `.remove_prefix()` | Removes characters from the beginning of the view |
| `.remove_suffix()` | Removes characters from the end of the view |
| `.find()` | Searches for a substring or character |

### 5. remove_prefix()

```cpp
#include <iostream>
#include <string_view>

int main()
{
    std::string_view text{ "Hello World" };

    text.remove_prefix(6);

    std::cout << text << '\n';

    return 0;
}
```

Output:

```text
World
```

This does not delete characters from the original string.

It simply changes where the view starts.

### 6. remove_suffix()

```cpp
#include <iostream>
#include <string_view>

int main()
{
    std::string_view text{ "Hello World" };

    text.remove_suffix(6);

    std::cout << text << '\n';

    return 0;
}
```

Output:

```text
Hello
```

Again, the original character data is not modified.

### 7. The lifetime problem with temporary strings

Be careful when constructing a `std::string_view` from a temporary `std::string`.

Dangerous example:

```cpp
#include <string>
#include <string_view>

int main()
{
    std::string_view view{ std::string{ "Hello" } };

    // The temporary string is destroyed at the end
    // of this statement. view is now dangling.

    return 0;
}
```

The view does not extend the lifetime of the temporary string.

### 8. When should you use string vs string_view?

A useful rule:

**Use std::string when:**

- You need to store text.
- You need to modify text.
- You need the object to own its characters.
- You need to return an independently owned string.

**Use std::string_view when:**

- You only need to read text.
- You want to avoid unnecessary string copies.
- You know the original character data will remain valid.

### Example combining both

```cpp
#include <iostream>
#include <string>
#include <string_view>

void printMessage(std::string_view message)
{
    std::cout << message << '\n';
}

int main()
{
    std::string message{ "Learning C++" };

    printMessage(message);
    printMessage("Hello World");

    return 0;
}
```

This function can accept both a `std::string` and a string literal.

---
