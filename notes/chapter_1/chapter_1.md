# Chapter 1 — C++ Basics

**Resource:** [LearnCpp.com](https://www.learncpp.com/)
**IDE:** CLion
**Language Standard:** C++23

---

## 1.1 Statements and the Structure of a Program

A statement is an instruction that tells the computer to perform an action.

Most C++ statements end with a semicolon (`;`).

Example:

```cpp
int age = 19;
std::cout << age;
```

### Basic structure of a C++ program

```cpp
#include <iostream>

int main()
{
    std::cout << "Hello World!\n";

    return 0;
}
```

Explanation:

- `#include <iostream>`: Includes the input/output library.
- `int main()`: Defines the main function.
- `{ }`: Defines a block of code.
- `std::cout`: Displays output.
- `return 0`: Indicates successful program termination.

### Important concepts

**Statement:** An instruction that performs an action.

**Expression:** A combination of variables, operators and values that produces a result.

**Function:** A reusable block of code that performs a task.

**Block:** A group of statements enclosed within curly braces.

---

## 1.2 Comments

Comments are notes written inside source code.

They are ignored by the compiler and help programmers understand the code.

### Single-line comments

Use `//`.

```cpp
// This is a single-line comment

int age = 19;
```

### Multi-line comments

Use `/* */`.

```cpp
/*
This is a multi-line comment.
It can span multiple lines.
*/

int age = 19;
```

### Best practices

- Explain why something is done.
- Avoid unnecessary comments.
- Keep comments updated.
- Write readable code.

---

## 1.3 Introduction to Objects and Variables

An object is a region of memory that can store information.

A variable is a named object.

Example:

```cpp
int age = 19;
```

Here:

- `int` is the data type.
- `age` is the variable name.
- `19` is the initial value.

### Declaring a variable

```cpp
int age;
```

This introduces a variable named `age`.

### Initializing a variable

```cpp
int age = 19;
```

This creates the variable and gives it an initial value.

### Assigning a variable

```cpp
int age = 19;

age = 20;
```

The value of `age` changes from 19 to 20.

### Naming variables

Rules:

1. Variable names can contain letters, digits and underscores.
2. They cannot begin with a digit.
3. Spaces are not allowed.
4. C++ keywords cannot be used.
5. Names are case-sensitive.

Valid:

```cpp
int playerHealth;
int player_health;
int age2;
```

Invalid:

```cpp
// int 2age;
// int player health;
// int return;
```

### Naming conventions

Use descriptive names.

Bad:

```cpp
int x = 100;
```

Better:

```cpp
int playerHealth = 100;
```

---

## 1.4 Variable Assignment and Initialization

Initialization and assignment are different operations.

### 1. Copy initialization

```cpp
int x = 10;
```

### 2. Direct initialization

```cpp
int x(10);
```

### 3. Direct list initialization

```cpp
int x{10};
```

### 4. Copy list initialization

```cpp
int x = {10};
```

### Why use braces?

List initialization prevents certain narrowing conversions.

Example:

```cpp
int x{4.5}; // Compilation error
```

A floating-point value cannot be safely narrowed to an integer through list initialization.

### Assignment

```cpp
int x = 10;

x = 20;
```

The first line initializes the variable.

The second line changes its value.

### Multiple variables

```cpp
int a = 10;
int b = 20;

a = b;
```

Now:

- `a = 20`
- `b = 20`

The value of `b` is copied into `a`. They remain separate variables.

---

## 1.5 Introduction to iostream: cout, cin and endl

The `<iostream>` library provides input/output functionality.

### Output using std::cout

```cpp
#include <iostream>

int main()
{
    std::cout << "Hello World!\n";

    return 0;
}
```

`std::cout` displays output in the console.

The `<<` operator is called the stream insertion operator.

### Printing multiple values

```cpp
int age = 19;

std::cout << "My age is " << age << '\n';
```

### Input using std::cin

```cpp
#include <iostream>

int main()
{
    int age{};

    std::cout << "Enter your age: ";
    std::cin >> age;

    std::cout << "Your age is " << age << '\n';

    return 0;
}
```

`std::cin` receives input from the user.

The `>>` operator is called the stream extraction operator.

### Taking multiple inputs

```cpp
int a{};
int b{};

std::cin >> a >> b;
```

### std::endl vs '\n'

Both move the cursor to the next line.

```cpp
std::cout << "Hello\n";
std::cout << "World" << std::endl;
```

Difference:

- `'\n'` inserts a newline.
- `std::endl` inserts a newline and flushes the output buffer.

**Best practice:** Prefer `'\n'` unless you specifically need to flush the output buffer.

---

## 1.6 Uninitialized Variables and Undefined Behavior

An uninitialized variable is a variable that has not been given an initial value.

Example:

```cpp
int age;

std::cout << age;
```

Reading an uninitialized ordinary local variable like this results in undefined behavior.

### What is undefined behavior?

Undefined behavior means the C++ standard imposes no requirements on what happens.

The program might:

- Display an unexpected value.
- Appear to work.
- Crash.
- Produce different results on different runs.

### Always initialize variables

```cpp
int age{};
double salary{};
bool isAlive{};
```

These variables are value-initialized.

Their initial values are:

- `age = 0`
- `salary = 0.0`
- `isAlive = false`

**Best practice:** Initialize variables when they are declared.

---

## 1.7 Keywords and Identifiers

### Keywords

Keywords are reserved words with predefined meanings in C++.

Examples:

```cpp
int
return
if
else
while
for
class
public
private
void
```

These cannot be used as variable or function names.

### Identifiers

Identifiers are names created by programmers.

Examples:

```cpp
int playerHealth;
int score;
int totalMarks;
```

### Case sensitivity

C++ is case-sensitive.

```cpp
int age = 19;
int Age = 20;
```

`age` and `Age` are two different identifiers.

---

## 1.8 Whitespace and Basic Formatting

Whitespace includes:

- Spaces.
- Tabs.
- Newlines.

C++ generally ignores unnecessary whitespace.

These statements are equivalent:

```cpp
int age = 19;
```

```cpp
int
age
=
19
;
```

However, proper formatting improves readability.

### Recommended formatting

```cpp
#include <iostream>

int main()
{
    int age{19};

    if (age >= 18)
    {
        std::cout << "Adult\n";
    }

    return 0;
}
```

### Indentation

Common conventions:

- Use 4 spaces per indentation level.
- Keep indentation consistent.
- Separate logical sections.
- Avoid unnecessarily long lines.

---

## 1.9 Introduction to Literals and Operators

### Literals

A literal is a fixed value written directly in source code.

Examples:

```cpp
10
3.14
'A'
"Hello"
true
```

Types of literals:

| Literal | Example |
|---|---|
| Integer | `100` |
| Floating-point | `3.14` |
| Character | `'A'` |
| String | `"Hello"` |
| Boolean | `true` |

### Operators

Operators perform operations on values.

#### Arithmetic operators

| Operator | Meaning | Example |
|---|---|---|
| `+` | Addition | `a + b` |
| `-` | Subtraction | `a - b` |
| `*` | Multiplication | `a * b` |
| `/` | Division | `a / b` |
| `%` | Remainder | `a % b` |

Example:

```cpp
#include <iostream>

int main()
{
    int a = 10;
    int b = 3;

    std::cout << a + b << '\n'; // 13
    std::cout << a - b << '\n'; // 7
    std::cout << a * b << '\n'; // 30
    std::cout << a / b << '\n'; // 3
    std::cout << a % b << '\n'; // 1

    return 0;
}
```

### Important: Integer division

When both operands are integers, division produces an integer result.

```cpp
int result = 5 / 2;
```

Result:

```text
2
```

The decimal portion is discarded.

To get a floating-point result:

```cpp
double result = 5.0 / 2;
```

Result:

```text
2.5
```

---

## 1.10 Introduction to Expressions

An expression is a combination of values, variables, operators or function calls that produces a value or identifies an object or function.

Example:

```cpp
int result = 10 + 20;
```

`10 + 20` is an expression.

### Expression examples

```cpp
5 + 3
age * 2
x / y
```

### Operator precedence

Operator precedence determines how operators are grouped.

Example:

```cpp
int result = 2 + 3 * 4;
```

Multiplication has higher precedence than addition.

Therefore:

```text
2 + 12 = 14
```

Using parentheses:

```cpp
int result = (2 + 3) * 4;
```

Result:

```text
20
```

**Best practice:** Use parentheses when they make complicated expressions easier to understand.

---

## 1.11 Developing Your First Program

Let's create a basic calculator.

```cpp
#include <iostream>

int main()
{
    int a{};
    int b{};

    std::cout << "Enter two numbers: ";
    std::cin >> a >> b;

    std::cout << "Addition: " << a + b << '\n';
    std::cout << "Subtraction: " << a - b << '\n';
    std::cout << "Multiplication: " << a * b << '\n';

    return 0;
}
```

### Concepts used

- Header inclusion.
- Main function.
- Variable declaration.
- Initialization.
- User input.
- Console output.
- Arithmetic operators.
- Expressions.


---