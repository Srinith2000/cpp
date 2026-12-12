

# Chapter 6 — Operators

---

## 6.1 Operator Precedence and Associativity

An **operator** performs an operation on one or more operands.

```cpp
int result { 2 + 3 };
```

- `+` is the operator.
- `2` and `3` are operands.
- `5` is the result.

### Operator precedence

Precedence determines which operator is grouped first in an expression.

```cpp
int result { 4 + 2 * 3 };
```

Multiplication has higher precedence than addition.

So C++ groups this as:

```cpp
4 + (2 * 3)
4 + 6
// 10
```

Not:

```cpp
(4 + 2) * 3
// 18
```

### Associativity

Associativity determines how operators of the same precedence are grouped.

For example:

```cpp
int result { 10 - 5 - 2 };
```

Subtraction has left-to-right associativity:

```cpp
(10 - 5) - 2
5 - 2
// 3
```

### Important examples

```cpp
int a { 10 + 2 * 3 };   // 16
int b { (10 + 2) * 3 }; // 36
int c { 20 / 5 * 2 };   // 8
int d { 10 - 3 - 2 };  // 5
```

**Best practice:** Use parentheses whenever an expression might be confusing. Even if you know the precedence rules, readable code is more important than saving parentheses.

---

## 6.2 Arithmetic Operators

C++ provides arithmetic operators for mathematical calculations.

| Operator | Meaning | Example |
|---|---|---|
| `+` | Addition | `5 + 2` |
| `-` | Subtraction | `5 - 2` |
| `*` | Multiplication | `5 * 2` |
| `/` | Division | `10 / 2` |
| `%` | Remainder | `10 % 3` |

### Unary operators

A unary operator works with one operand.

```cpp
int x { 5 };

int a { +x }; // 5
int b { -x }; // -5
```

### Integer division

When both operands are integers, division produces an integer result. The fractional part is discarded.

```cpp
int a { 7 / 2 }; // 3
```

If you want a decimal result, use floating-point values:

```cpp
double b { 7.0 / 2.0 }; // 3.5
```

You can also convert one operand:

```cpp
int x { 7 };
int y { 2 };

double result { static_cast<double>(x) / y };
// 3.5
```

### Division by zero

Never divide an integer by zero. Integer division by zero causes undefined behavior.

```cpp
int x { 10 };
int y { 0 };

// int result { x / y }; // Don't do this!
```

### Arithmetic assignment operators

These operators combine an arithmetic operation with assignment.

| Operator | Equivalent |
|---|---|
| `x += 5` | `x = x + 5` |
| `x -= 5` | `x = x - 5` |
| `x *= 5` | `x = x * 5` |
| `x /= 5` | `x = x / 5` |
| `x %= 5` | `x = x % 5` |

Example:

```cpp
int score { 100 };

score += 20; // 120
score -= 10; // 110
score *= 2;  // 220
score /= 2;  // 110
```

These are especially useful when updating variables.

---

## 6.3 Remainder and Exponentiation

### Remainder operator `%`

The remainder operator returns the remainder after integer division.

```cpp
int result { 10 % 3 };
```

10 divided by 3 gives 3, with a remainder of 1.

Therefore:

```cpp
// result = 1
```

More examples:

```cpp
std::cout << 10 % 2 << '\n'; // 0
std::cout << 10 % 3 << '\n'; // 1
std::cout << 15 % 4 << '\n'; // 3
std::cout << 20 % 6 << '\n'; // 2
```

The `%` operator requires integral operands. You cannot use it directly with `double`.

### Where is remainder useful?

**Check whether a number is even or odd:**

```cpp
int number { 7 };

if (number % 2 == 0)
{
    std::cout << "Even";
}
else
{
    std::cout << "Odd";
}
```

**Check divisibility:**

```cpp
if (number % 5 == 0)
{
    std::cout << "Divisible by 5";
}
```

**Get the last digit of a number:**

```cpp
int number { 1234 };

int lastDigit { number % 10 };
// 4
```

### Negative numbers and remainder

In C++, the remainder takes the sign of the left operand.

```cpp
std::cout << -7 % 3 << '\n'; // -1
std::cout <<  7 % -3 << '\n'; // 1
```

### Exponentiation

C++ does not have a built-in exponentiation operator.

**Important:** `^` is NOT exponentiation in C++. It is the bitwise XOR operator.

To calculate powers, use `std::pow()` from `<cmath>`:

```cpp
#include <iostream>
#include <cmath>

int main()
{
    double result { std::pow(2.0, 3.0) };

    std::cout << result; // 8
}
```

`std::pow(base, exponent)` calculates the base raised to the exponent.

Remember that `std::pow()` returns a floating-point result, so be careful when converting it to an integer.

---

## 6.4 Increment/Decrement Operators and Side Effects

Increment means increasing a variable by 1.

Decrement means decreasing a variable by 1.

C++ provides:

| Operator | Meaning |
|---|---|
| `++` | Increment by 1 |
| `--` | Decrement by 1 |

### Prefix increment

The operator comes before the variable.

```cpp
int x { 5 };

int result { ++x };

std::cout << x;      // 6
std::cout << result; // 6
```

The variable is incremented first. The resulting value is then used.

### Postfix increment

The operator comes after the variable.

```cpp
int x { 5 };

int result { x++ };

std::cout << x;      // 6
std::cout << result; // 5
```

The old value is used first. The variable is incremented afterward.

### Prefix vs postfix

| Expression | Value used | Final variable value |
|---|---:|---:|
| `++x` | New value | Increased |
| `x++` | Old value | Increased |
| `--x` | New value | Decreased |
| `x--` | Old value | Decreased |

If you only want to increment or decrement a variable, both forms work:

```cpp
++x;
x++;
```

Prefer prefix increment when you don't need the old value. It avoids creating an unnecessary temporary for some types, particularly user-defined types.

### Side effects

A side effect occurs when an expression changes something outside of simply producing a value.

For example:

```cpp
int x { 5 };

++x; // Changes x
```

The variable has been modified. That modification is a side effect.

Avoid writing confusing expressions that modify the same variable multiple times.

```cpp
int x { 5 };

// Avoid expressions such as:
// int result { x++ + ++x };
```

The evaluation can be problematic because the same variable is being modified multiple times without a safe sequencing relationship.

**Best practice:** Keep increment and decrement operations in separate statements when possible.

---

## 6.5 The Comma Operator

The comma operator allows multiple expressions to be evaluated in one expression.

It evaluates:
1. The left operand first.
2. The right operand second.
3. The entire comma expression produces the value of the right operand.

Example:

```cpp
int x { 1 };
int y { 2 };

int result { (x++, y++) };
```

Step by step:

- `x++` uses the old value of `x`, then increments `x` to 2.
- `y++` uses the old value of `y`, then increments `y` to 3.
- The comma expression produces the old value of `y`, which is 2.

So:

```cpp
// x = 2
// y = 3
// result = 2
```

### Important distinction

Commas are used in many places in C++, but not every comma is the comma operator.

For example:

```cpp
int x { 1 }, y { 2 };
```

This comma separates two variable declarations. It is not the comma operator.

The comma operator is relatively uncommon. Writing separate statements is usually easier to understand.

---

## 6.6 The Conditional Operator

The conditional operator `?:` is also called the **ternary operator** because it uses three operands.

Syntax:

```cpp
condition ? expressionIfTrue : expressionIfFalse;
```

It works like a compact `if-else`.

Example:

```cpp
int age { 20 };

std::string result { (age >= 18) ? "Adult" : "Minor" };

std::cout << result;
```

If the condition is true, the first expression is selected. Otherwise, the second expression is selected.

### Equivalent if-else

Using a conditional operator:

```cpp
int number { 10 };

std::string result { (number > 0) ? "Positive" : "Not positive" };
```

Using if-else:

```cpp
int number { 10 };
std::string result;

if (number > 0)
{
    result = "Positive";
}
else
{
    result = "Not positive";
}
```

Both produce the same result.

### Another example

Find the larger of two numbers:

```cpp
int a { 20 };
int b { 30 };

int larger { (a > b) ? a : b };

std::cout << larger; // 30
```

**Best practice:** Use the conditional operator for short, simple choices. Use `if-else` when the logic becomes complicated.

---

## 6.7 Relational Operators and Floating-Point Comparisons

Relational operators compare two values.

They produce a Boolean result: `true` or `false`.

| Operator | Meaning | Example |
|---|---|---|
| `<` | Less than | `5 < 10` |
| `>` | Greater than | `10 > 5` |
| `<=` | Less than or equal to | `5 <= 5` |
| `>=` | Greater than or equal to | `10 >= 5` |
| `==` | Equal to | `5 == 5` |
| `!=` | Not equal to | `5 != 10` |

Example:

```cpp
int age { 20 };

std::cout << (age >= 18); // 1 (true)
std::cout << (age == 20); // 1 (true)
std::cout << (age != 20); // 0 (false)
```

### Assignment vs equality

These two operators are very different:

```cpp
int x { 5 };

x = 10;  // Assignment: changes x
x == 10; // Comparison: checks whether x equals 10
```

A common beginner mistake is accidentally using `=` instead of `==` in a condition.

### Floating-point comparison problem

Floating-point numbers cannot always represent decimal values exactly.

For example:

```cpp
#include <iostream>

int main()
{
    double result { 0.1 + 0.2 };

    std::cout << result << '\n';
    std::cout << (result == 0.3);
}
```

You might expect `result == 0.3` to be true. However, the stored values may differ slightly because of floating-point precision.

### Comparing using a tolerance

Instead of directly checking equality, compare the difference against a small tolerance.

```cpp
#include <iostream>
#include <cmath>

int main()
{
    double a { 0.1 + 0.2 };
    double b { 0.3 };

    constexpr double epsilon { 0.000001 };

    if (std::abs(a - b) < epsilon)
    {
        std::cout << "Approximately equal";
    }
}
```

`std::abs()` calculates the absolute value.

The tolerance represents how much difference you are willing to accept.

**Remember:** Direct equality comparisons are generally not recommended for calculated floating-point values.

---

## 6.8 Logical Operators

Logical operators allow us to combine or reverse Boolean conditions.

C++ provides three main logical operators:

| Operator | Meaning |
|---|---|
| `!` | Logical NOT |
| `&&` | Logical AND |
| `||` | Logical OR |

### Logical NOT `!`

Reverses a Boolean value.

```cpp
bool isStudent { true };

std::cout << !isStudent; // false
```

- `!true` becomes `false`.
- `!false` becomes `true`.

### Logical AND `&&`

Returns true only when both conditions are true.

| A | B | A && B |
|---|---|---|
| true | true | true |
| true | false | false |
| false | true | false |
| false | false | false |

Example:

```cpp
int age { 20 };
bool hasID { true };

if (age >= 18 && hasID)
{
    std::cout << "Entry allowed";
}
```

Both conditions must be true.

### Logical OR `||`

Returns true if at least one condition is true.

| A | B | A \|\| B |
|---|---|---|
| true | true | true |
| true | false | true |
| false | true | true |
| false | false | false |

Example:

```cpp
bool hasTicket { false };
bool isVIP { true };

if (hasTicket || isVIP)
{
    std::cout << "Entry allowed";
}
```

At least one condition must be true.

### Short-circuit evaluation

C++ uses short-circuit evaluation with `&&` and `||`.

This means the second condition might not be evaluated if the first condition already determines the result.

With `&&`:

```cpp
if (false && someCondition)
{
    // This block won't execute.
}
```

If the left side is false, the entire AND expression must be false. C++ does not need to evaluate the right side.

With `||`:

```cpp
if (true || someCondition)
{
    // This block executes.
}
```

If the left side is true, the entire OR expression must be true. C++ does not need to evaluate the right side.

### Practical example: Login validation

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string username { "admin" };
    std::string password { "12345" };

    if (username == "admin" && password == "12345")
    {
        std::cout << "Login successful";
    }
    else
    {
        std::cout << "Invalid credentials";
    }

    return 0;
}
```

### Combining conditions

```cpp
int age { 20 };
bool hasPermission { true };

if ((age >= 18 && hasPermission) || age >= 65)
{
    std::cout << "Access granted";
}
```

Parentheses make complicated conditions easier to read.

### De Morgan's Laws

These are useful rules for understanding logical expressions.

```cpp
!(A && B)
```

is equivalent to:

```cpp
!A || !B
```

And:

```cpp
!(A || B)
```

is equivalent to:

```cpp
!A && !B
```

In simple words:

- NOT (A AND B) = NOT A OR NOT B.
- NOT (A OR B) = NOT A AND NOT B.

### Logical operators vs bitwise operators

Do not confuse these:

| Logical | Bitwise |
|---|---|
| `&&` | `&` |
| `||` | `|` |
| `!` | `~` |

Logical operators work with Boolean conditions. Bitwise operators work on individual bits of integer values. Bitwise operators are covered in the optional Bit Manipulation chapter.

---

