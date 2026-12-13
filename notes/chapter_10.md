# Chapter 10: Type Conversion, Type Aliases, and Type Deduction

---

## 10.1 Implicit Type Conversion

**Type conversion** is the process of converting a value from one data type to another.

For example:

```cpp
int number{10};

double decimal{number};
```

Here, `number` is an `int`, but `decimal` is a `double`.

C++ automatically converts the integer value `10` into the floating-point value `10.0`.

This is called **implicit type conversion**.

### What is implicit conversion?

Implicit conversion happens automatically when C++ expects one type but receives another compatible type.

Example 1: Variable initialization

```cpp
double price{100};
```

The integer `100` is automatically converted to `double`.

Example 2: Assignment

```cpp
int number{10};

double value{};

value = number;
```

Example 3: Function arguments

```cpp
#include <iostream>

void printNumber(double number)
{
    std::cout << number << '\n';
}

int main()
{
    printNumber(10);
}
```

The function expects a `double`, but we provide an `int`.

C++ automatically converts it.

Example 4: Return values

```cpp
double getValue()
{
    return 10;
}
```

The function promises to return a `double`, so the integer value is converted to `double`.

### Explicit vs implicit conversion

**Implicit conversion:** The compiler performs the conversion automatically.

```cpp
double value{10};
```

**Explicit conversion:** The programmer requests the conversion.

```cpp
double value{10.5};

int number{static_cast<int>(value)};
```

Here, `number` becomes `10`.

We will study `static_cast` in lesson 10.6.

### Important

Not every conversion is allowed.

```cpp
int number{"hello"}; // Compilation error
```

C++ does not have a standard implicit conversion from a string literal to an integer.

Also, brace initialization rejects many narrowing conversions:

```cpp
int number{3.14}; // Compilation error
```

This prevents accidental loss of information.

---

## 10.2 Floating-Point and Integral Promotion

C++ sometimes automatically converts smaller numeric types into larger types before performing operations.

This is called **numeric promotion**.

There are two main categories:

1. Integral promotion
2. Floating-point promotion

### A. Integral promotion

Smaller integral types such as:

- `bool`
- `char`
- `signed char`
- `unsigned char`
- `short`
- `unsigned short`

are commonly promoted to `int` or `unsigned int` before arithmetic operations.

For example:

```cpp
#include <iostream>

int main()
{
    char a{10};
    char b{20};

    auto result{a + b};

    std::cout << result << '\n';
}
```

You might expect the result to be a `char` because both variables are `char`.

However, the values are promoted to `int` before addition.

Therefore, `result` is an `int`.

### Why does this happen?

Many processors operate efficiently on values of their natural integer size.

C++ uses integral promotions to make operations involving smaller integer types work consistently and efficiently.

### B. Floating-point promotion

A `float` is automatically promoted to a `double` when required.

```cpp
#include <iostream>

void printNumber(double value)
{
    std::cout << value << '\n';
}

int main()
{
    float number{5.5f};

    printNumber(number);
}
```

The `float` argument is promoted to `double`.

### Numeric promotion is value-preserving

A promotion is designed to preserve the value.

Examples:

```cpp
char letter{'A'};

int number{letter};
```

The character's underlying integer value is preserved.

```cpp
float value{5.5f};

double result{value};
```

The floating-point value is promoted to `double`.

### Important distinction

Not every conversion to a larger type is a promotion.

For example:

```cpp
int number{10};

long result{number};
```

This is a numeric conversion, not a numeric promotion.

Remember:

- `char` to `int`: integral promotion.
- `float` to `double`: floating-point promotion.
- `int` to `long`: numeric conversion.

<Cite refs={["turn468436search5"]}/>

---

## 10.3 Numeric Conversions

A **numeric conversion** is a conversion between numeric types that is not classified as a numeric promotion.

Numeric conversions can sometimes lose information.

### 1. Integral to integral

```cpp
int number{100};

short smallNumber{static_cast<short>(number)};
```

Here, an `int` is converted into a `short`.

If the value cannot be represented by the destination type, the conversion can produce an unexpected result.

### 2. Floating-point to integral

```cpp
double price{99.99};

int roundedPrice{static_cast<int>(price)};
```

Output:

```text
99
```

The fractional part is discarded.

**Important:** This does not round to the nearest integer. It truncates toward zero.

Examples:

| Original | Converted to int |
|---|---:|
| 5.9 | 5 |
| 5.1 | 5 |
| -5.9 | -5 |
| -5.1 | -5 |

If the truncated value cannot fit in the destination integer type, the behavior is undefined. Avoid such conversions.

### 3. Integral to floating-point

```cpp
int number{10};

double value{static_cast<double>(number)};
```

The integer becomes `10.0`.

Large integers may not be represented exactly by floating-point types.

### 4. Floating-point to floating-point

```cpp
double value{3.1415926535};

float result{static_cast<float>(value)};
```

A `float` usually has less precision than a `double`, so some precision may be lost.

### Summary

| Conversion | Example | Possible issue |
|---|---|---|
| `int` to `short` | 100 to short | Destination range |
| `double` to `int` | 5.9 to 5 | Fraction discarded |
| `int` to `double` | 10 to 10.0 | Large values may lose precision |
| `double` to `float` | double to float | Precision or range loss |

**Remember:** Numeric promotions are value-preserving. Other numeric conversions may lose information.

---

## 10.4 Narrowing Conversions, List Initialization, and constexpr Initializers

A **narrowing conversion** is a potentially unsafe conversion where the destination type might not be able to represent the original value exactly.

Examples:

```cpp
double value{3.14};

int number = value; // Narrowing conversion
```

This is allowed with copy initialization, but the fractional part is discarded.

However:

```cpp
int number{3.14}; // Compilation error
```

Brace initialization rejects narrowing conversions.

This is one reason brace initialization is recommended for variable initialization.

### Common narrowing conversions

**1. Floating-point to integral**

```cpp
int number{3.99}; // Error
```

**2. Larger floating-point type to smaller floating-point type**

```cpp
float number{3.1415926535}; // Narrowing error
```

The literal `3.1415926535` is a `double`.

**3. Larger integer type to smaller integer type**

```cpp
int number{1000};

short value{number}; // Narrowing error
```

### What about constexpr?

C++ allows certain narrowing-looking conversions in list initialization when the compiler can prove the value is safe and representable at compile time.

Example:

```cpp
constexpr int value{10};

char letter{value};
```

This can compile if `10` is representable by `char`.

But:

```cpp
constexpr int value{500};

char letter{value}; // Compilation error
```

The value `500` is outside the range of an ordinary 8-bit signed `char`.

The important idea is that compile-time constants can sometimes allow the compiler to verify that a conversion is safe.

### Why should we care?

Compare:

```cpp
int health = 99.9;
```

and:

```cpp
int health{99.9}; // Compilation error
```

The second version catches an accidental loss of information.

**Best practice:** Prefer brace initialization for ordinary variable initialization unless you have a specific reason not to.

<Cite refs={["turn468436search10"]}/>

---

## 10.5 Arithmetic Conversions

What happens when we perform an operation using two different numeric types?

Example:

```cpp
int a{10};
double b{2.5};

auto result{a + b};
```

What is the type of `result`?

It is `double`.

Why?

C++ uses a set of rules called the **usual arithmetic conversions** to determine a common type for operands of many arithmetic and comparison operators.

The operands are converted to compatible types before the operation is performed.

### Example 1: int and double

```cpp
int a{10};
double b{2.5};

std::cout << a + b;
```

The integer is converted to `double`.

Calculation:

```text
10.0 + 2.5 = 12.5
```

### Example 2: int and float

```cpp
int a{10};
float b{2.5f};

auto result{a + b};
```

The integer is converted to `float`.

The result is a `float`.

### Example 3: Integer division

This is a very common beginner mistake.

```cpp
int a{10};
int b{4};

double result{a / b};

std::cout << result;
```

Output:

```text
2
```

Why isn't the output `2.5`?

Because both operands are integers.

C++ performs integer division first:

```text
10 / 4 = 2
```

Then the integer result is converted to `double`:

```text
2 becomes 2.0
```

### Correct approach

Convert at least one operand before division:

```cpp
int a{10};
int b{4};

double result{static_cast<double>(a) / b};

std::cout << result;
```

Output:

```text
2.5
```

Another way:

```cpp
double result{10.0 / 4};
```

### Example 4: Signed and unsigned integers

Be careful when mixing signed and unsigned values.

```cpp
#include <iostream>

int main()
{
    int a{-1};
    unsigned int b{2};

    std::cout << (a < b) << '\n';
}
```

On typical systems, this prints:

```text
0
```

Why?

The usual arithmetic conversions can convert the signed operand to an unsigned type.

The value `-1` becomes a very large unsigned value, so the comparison is false.

**Best practice:** Avoid mixing signed and unsigned values unnecessarily, especially in comparisons.

### Key takeaway

Before performing arithmetic, C++ determines a common type for the operands.

This can change the result of an operation, particularly when integers and floating-point values are mixed.

---

## 10.6 Explicit Type Conversion (Casting) and static_cast

Sometimes we want to tell C++ exactly how to convert a value.

This is called **explicit type conversion**, or casting.

C++ supports five cast operators:

1. C-style cast
2. `static_cast`
3. `const_cast`
4. `dynamic_cast`
5. `reinterpret_cast`

For now, the most important one is `static_cast`.

### What is static_cast?

`static_cast` explicitly converts a value from one compatible type to another.

Syntax:

```cpp
static_cast<destination_type>(value)
```

Example:

```cpp
double value{9.8};

int number{static_cast<int>(value)};
```

The result is `9`.

### Example 1: int to double

```cpp
int number{10};

double value{static_cast<double>(number)};
```

### Example 2: double to int

```cpp
double price{99.99};

int wholePrice{static_cast<int>(price)};
```

The result is `99`.

### Example 3: Fixing integer division

```cpp
#include <iostream>

int main()
{
    int a{10};
    int b{4};

    double result{static_cast<double>(a) / b};

    std::cout << result << '\n';
}
```

Output:

```text
2.5
```

### Why use static_cast instead of a C-style cast?

C++ also allows:

```cpp
int number = (int)3.14;
```

This is called a C-style cast.

But C-style casts can perform several different kinds of conversions, making code harder to understand and potentially unsafe.

Prefer:

```cpp
int number{static_cast<int>(3.14)};
```

It makes the conversion explicit and easier to identify.

**Remember:** `static_cast` does not magically make an unsafe conversion safe. You must still ensure the value is representable in the destination type.

---

## 10.7 Typedefs and Type Aliases

Sometimes a data type is long or complicated.

Instead of repeatedly writing the same type, we can create another name for it.

This is called a **type alias**.

### Using keyword

Syntax:

```cpp
using AliasName = ExistingType;
```

Example:

```cpp
using Distance = double;

int main()
{
    Distance distance{15.5};
}
```

Here, `Distance` is an alias for `double`.

The compiler treats `Distance` exactly like `double`.

### Why use type aliases?

Imagine:

```cpp
unsigned long long int playerExperience{};
```

Writing this repeatedly can become annoying.

We can create an alias:

```cpp
using Experience = unsigned long long;

int main()
{
    Experience playerXP{5000};
    Experience enemyXP{1000};
}
```

Now the code is easier to read.

### typedef

C++ also supports an older way of creating aliases called `typedef`.

```cpp
typedef double Distance;
```

This does the same thing as:

```cpp
using Distance = double;
```

For modern C++, prefer `using`.

### Important: Type aliases do not create new types

Consider:

```cpp
using Miles = double;
using Kilometers = double;

int main()
{
    Miles distance{10.0};
    Kilometers distance2{15.0};

    distance = distance2; // Valid!
}
```

Why is this allowed?

Because both `Miles` and `Kilometers` are just aliases for `double`.

They are not separate types.

This means type aliases improve readability but do not provide type safety.

### Naming convention

A common convention is to begin type alias names with a capital letter.

Examples:

```cpp
using Distance = double;
using PlayerHealth = int;
using Experience = unsigned long long;
```

---

## 10.8 Type Deduction for Objects Using the auto Keyword

One of the most useful C++ features is `auto`.

It allows the compiler to determine the type of a variable automatically from its initializer.

This is called **type deduction** or **type inference**.

### Without auto

```cpp
int number{10};

double price{99.99};

std::string name{"Player"};
```

We explicitly specify every type.

### With auto

```cpp
auto number{10};

auto price{99.99};

auto name{std::string{"Player"}};
```

The compiler determines the types:

| Variable | Deduced type |
|---|---|
| `number` | `int` |
| `price` | `double` |
| `name` | `std::string` |

### Why use auto?

It reduces repetition and becomes especially useful when dealing with complicated types.

Example:

```cpp
auto health{100};
auto gold{50};
auto attack{10};
```

The compiler deduces all three as `int`.

### Important: auto needs an initializer

This is invalid:

```cpp
auto number; // Error
```

The compiler has no value from which to determine the type.

Correct:

```cpp
auto number{10};
```

### auto drops const

Consider:

```cpp
const int number{10};

auto value{number};
```

What is the type of `value`?

It is `int`, not `const int`.

By default, `auto` drops the top-level `const` qualifier during deduction.

If you want to preserve const:

```cpp
const auto value{number};
```

Now `value` is `const int`.

### auto drops references

Consider:

```cpp
int number{10};

int& reference{number};

auto value{reference};
```

The type of `value` is `int`, not `int&`.

If you want to preserve the reference:

```cpp
auto& value{reference};
```

Now `value` is a reference to the original variable.

### auto with const and references

| Declaration | Deduced type |
|---|---|
| `auto a{number};` | `int` |
| `const auto a{number};` | `const int` |
| `auto& a{number};` | `int&` |
| `const auto& a{number};` | `const int&` |

### When should you use auto?

Use `auto` when:

- The type is obvious from the initializer.
- The type is long or complicated.
- You are working with iterators or templates (we will study these later).

Avoid using it when the type is unclear and explicit typing would make the code easier to understand.

---

## 10.9 Type Deduction for Functions

We have already seen that `auto` can deduce variable types.

It can also deduce a function's return type.

### Normal function

```cpp
int add(int a, int b)
{
    return a + b;
}
```

Here, we explicitly specify that the function returns an `int`.

### Function with auto

```cpp
auto add(int a, int b)
{
    return a + b;
}
```

The compiler examines the return statement and deduces that the return type is `int`.

### Example 2: Returning a double

```cpp
auto calculatePrice()
{
    return 99.99;
}
```

The compiler deduces the return type as `double`.

### Important rules

**1. All return statements must deduce the same type.**

This is invalid:

```cpp
auto getValue(bool condition)
{
    if (condition)
    {
        return 10;
    }

    return 10.5;
}
```

The first return produces an `int`, while the second produces a `double`.

The compiler cannot deduce one consistent return type.

**2. The function definition must be available before its return type is needed.**

For example, the compiler needs to see the function definition to determine its deduced return type.

**3. Avoid auto for ordinary functions when the return type is already clear.**

Compare:

```cpp
int calculateDamage(int attack, int defense)
{
    return attack - defense;
}
```

and:

```cpp
auto calculateDamage(int attack, int defense)
{
    return attack - defense;
}
```

Both work, but the first makes the intended return type immediately obvious.

### When is auto useful for functions?

It becomes especially useful when working with complicated return types, templates, and generic programming.

We will use it more in later chapters.

---
