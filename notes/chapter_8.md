

# Chapter 8 — Control Flow

---

## 8.1 Control Flow Introduction

When a C++ program runs, the CPU executes instructions in a particular order.

This order is called the **execution path**.

Consider:

```cpp
#include <iostream>

int main()
{
    std::cout << "One\n";
    std::cout << "Two\n";
    std::cout << "Three\n";

    return 0;
}
```

Output:

```text
One
Two
Three
```

This is called sequential execution.

But what if we want the program to:
- Execute something only when a condition is true?
- Repeat an operation 100 times?
- Stop executing when a condition is met?
- Choose between multiple options?

This is where control flow comes in.

### Categories of control flow

| Category | C++ constructs |
|---|---|
| Conditional statements | `if`, `else`, `switch` |
| Loops | `while`, `do-while`, `for` |
| Jumps | `break`, `continue`, `goto` |
| Function control | Function calls, `return` |
| Program termination | `std::exit()`, `std::abort()` |
| Exception handling | `try`, `throw`, `catch` |

Control flow allows us to change the normal execution path of a program.

---

## 8.2 If Statements and Blocks

An `if` statement executes code only when a condition evaluates to true.

Syntax:

```cpp
if (condition)
{
    // Executes if condition is true
}
```

Example:

```cpp
#include <iostream>

int main()
{
    int age { 20 };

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

### 1. If-else statements

Use `else` when you want to execute something if the condition is false.

```cpp
int age { 16 };

if (age >= 18)
{
    std::cout << "Adult";
}
else
{
    std::cout << "Minor";
}
```

Output:

```text
Minor
```

### 2. Else-if statements

Use `else if` when you have multiple conditions.

```cpp
int marks { 85 };

if (marks >= 90)
{
    std::cout << "Grade A";
}
else if (marks >= 75)
{
    std::cout << "Grade B";
}
else if (marks >= 50)
{
    std::cout << "Grade C";
}
else
{
    std::cout << "Fail";
}
```

Output:

```text
Grade B
```

C++ checks conditions from top to bottom.

Once a condition is true, its corresponding block executes and the remaining branches are skipped.

### 3. Nested if statements

An `if` statement inside another `if` statement is called a nested if.

```cpp
int age { 20 };
bool hasID { true };

if (age >= 18)
{
    if (hasID)
    {
        std::cout << "Entry allowed";
    }
}
```

### 4. Blocks

Always use curly braces for the body of an `if` statement, even if there is only one statement.

```cpp
if (age >= 18)
{
    std::cout << "Adult";
}
```

This improves readability and prevents mistakes when adding more statements later.

---

## 8.3 Common If Statement Problems

There are several common mistakes beginners make when writing conditional statements.

### 1. Accidental assignment instead of comparison

Incorrect:

```cpp
int x { 10 };

if (x = 5)
{
    std::cout << "Hello";
}
```

Here, `=` assigns 5 to `x`.

It does not compare the values.

Correct:

```cpp
if (x == 5)
{
    std::cout << "Hello";
}
```

Remember:

- `=` means assignment.
- `==` means equality comparison.

### 2. Dangling else

Consider:

```cpp
int x { 10 };

if (x > 5)
    if (x < 20)
        std::cout << "Inside range";
    else
        std::cout << "Outside range";
```

Which `if` does the `else` belong to?

In C++, an `else` belongs to the nearest unmatched `if`.

This is called the dangling else problem.

Avoid confusion by using braces:

```cpp
if (x > 5)
{
    if (x < 20)
    {
        std::cout << "Inside range";
    }
    else
    {
        std::cout << "Outside range";
    }
}
```

### 3. Null statements

A null statement is simply a semicolon.

```cpp
if (x > 10);
{
    std::cout << "Hello";
}
```

The semicolon immediately after the `if` ends the statement.

The block executes independently, regardless of the condition.

This is usually a bug.

Correct:

```cpp
if (x > 10)
{
    std::cout << "Hello";
}
```

**Remember:** Be careful with unnecessary semicolons after `if`, `else`, and loop conditions.

---

## 8.4 Constexpr If Statements

A normal `if` statement makes a decision at runtime.

A `constexpr if` statement, written as `if constexpr`, makes a compile-time decision.

Syntax:

```cpp
if constexpr (condition)
{
    // Compile-time selected branch
}
else
{
    // Alternative branch
}
```

The condition must be a constant expression.

Example:

```cpp
#include <iostream>

int main()
{
    constexpr int value { 10 };

    if constexpr (value > 5)
    {
        std::cout << "Greater than 5";
    }
    else
    {
        std::cout << "5 or less";
    }

    return 0;
}
```

Output:

```text
Greater than 5
```

### Difference between if and if constexpr

| Normal `if` | `if constexpr` |
|---|---|
| Runtime decision | Compile-time decision |
| Both branches must generally be valid | A discarded branch can avoid instantiation in templates |
| Condition can depend on runtime values | Condition must be a constant expression |

### Important use: Templates

`if constexpr` is particularly useful in template programming.

```cpp
#include <iostream>
#include <type_traits>

template <typename T>
void printType(T value)
{
    if constexpr (std::is_integral_v<T>)
    {
        std::cout << "Integer type\n";
    }
    else
    {
        std::cout << "Non-integer type\n";
    }
}

int main()
{
    printType(10);
    printType(3.14);

    return 0;
}
```

Output:

```text
Integer type
Non-integer type
```

Here, the compiler chooses the appropriate branch based on the type.

---

## 8.5 Switch Statement Basics

A `switch` statement is useful when you need to select between multiple fixed values.

Imagine creating a menu:

```cpp
#include <iostream>

int main()
{
    int choice { 2 };

    switch (choice)
    {
        case 1:
            std::cout << "Start Game";
            break;

        case 2:
            std::cout << "Settings";
            break;

        case 3:
            std::cout << "Exit";
            break;

        default:
            std::cout << "Invalid choice";
            break;
    }

    return 0;
}
```

Output:

```text
Settings
```

### Understanding switch

```cpp
switch (expression)
{
    case value1:
        // Code
        break;

    case value2:
        // Code
        break;

    default:
        // Code
        break;
}
```

- `switch` evaluates the expression.
- `case` specifies a possible matching value.
- `break` exits the switch.
- `default` executes when no case matches.

### Important rules

A traditional switch condition must have an integral or enumeration type.

Common types include:
- `int`
- `char`
- `bool`
- Enumeration types

You cannot directly switch on a `std::string`.

Example:

```cpp
char grade { 'A' };

switch (grade)
{
    case 'A':
        std::cout << "Excellent";
        break;

    case 'B':
        std::cout << "Good";
        break;

    case 'C':
        std::cout << "Average";
        break;

    default:
        std::cout << "Invalid grade";
        break;
}
```

### When should you use switch?

Use `switch` when:
- You are checking one variable against several fixed values.
- You are building menus.
- You are working with enum values.

Use `if-else` when:
- You are checking ranges.
- You are combining multiple conditions.
- You are comparing unrelated expressions.

---

## 8.6 Switch Fallthrough and Scoping

### 1. What is fallthrough?

Normally, we use `break` to stop execution inside a switch.

What happens if we forget it?

```cpp
int choice { 1 };

switch (choice)
{
    case 1:
        std::cout << "One\n";

    case 2:
        std::cout << "Two\n";

    case 3:
        std::cout << "Three\n";
}
```

Output:

```text
One
Two
Three
```

This happens because execution continues into the following cases.

This is called **fallthrough**.

### 2. Using break

```cpp
switch (choice)
{
    case 1:
        std::cout << "One\n";
        break;

    case 2:
        std::cout << "Two\n";
        break;

    case 3:
        std::cout << "Three\n";
        break;
}
```

Now only the matching case executes.

### 3. Intentional fallthrough

Sometimes fallthrough is useful.

For example, suppose multiple menu choices should execute the same code.

```cpp
int choice { 1 };

switch (choice)
{
    case 1:
    case 2:
    case 3:
        std::cout << "Valid selection";
        break;

    default:
        std::cout << "Invalid selection";
        break;
}
```

All three choices execute the same statement.

You can also explicitly document intentional fallthrough using `[[fallthrough]]`.

```cpp
switch (choice)
{
    case 1:
        std::cout << "One\n";
        [[fallthrough]];

    case 2:
        std::cout << "Two\n";
        break;
}
```

### 4. Scoping in switch statements

Variables declared directly inside a switch body can cause problems when control jumps between case labels.

Problematic:

```cpp
switch (choice)
{
    case 1:
        int value { 10 };
        std::cout << value;
        break;

    case 2:
        std::cout << "Second case";
        break;
}
```

A jump to `case 2` would bypass the initialization of `value`.

A simple solution is to create a block for each case:

```cpp
switch (choice)
{
    case 1:
    {
        int value { 10 };
        std::cout << value;
        break;
    }

    case 2:
    {
        std::cout << "Second case";
        break;
    }
}
```

**Best practice:** Use braces around case bodies when declaring local variables.

---

## 8.7 Goto Statements

The `goto` statement allows you to jump to a labelled statement elsewhere in the same function.

Example:

```cpp
#include <iostream>

int main()
{
    std::cout << "Start\n";

    goto skip;

    std::cout << "This is skipped\n";

skip:
    std::cout << "End\n";

    return 0;
}
```

Output:

```text
Start
End
```

### Syntax

```cpp
goto label;

// Other code

label:
    // Code to execute
```

### Why is goto discouraged?

Excessive use of `goto` makes programs difficult to understand.

Imagine a program jumping backwards and forwards across hundreds of lines.

This can create something called spaghetti code.

Prefer:
- `if-else`
- Loops
- Functions
- `break`
- `continue`

These constructs make program flow easier to understand.

**Remember:** `goto` has legitimate specialized uses, but beginners should generally avoid it.

---

## 8.8 Introduction to Loops and While Statements

Loops allow us to execute a block of code repeatedly.

Imagine printing numbers from 1 to 100.

Without loops, you would need 100 separate print statements.

Loops solve this problem.

### 1. While loop

A while loop repeats as long as its condition is true.

Syntax:

```cpp
while (condition)
{
    // Repeated code
}
```

Example:

```cpp
#include <iostream>

int main()
{
    int count { 1 };

    while (count <= 5)
    {
        std::cout << count << '\n';

        ++count;
    }

    return 0;
}
```

Output:

```text
1
2
3
4
5
```

### 2. Understanding the execution

Initially:

```cpp
int count { 1 };
```

The condition is checked:

```cpp
count <= 5
```

Since it is true, the loop executes.

Then:

```cpp
++count;
```

The value increases.

This continues until `count` becomes 6.

At that point:

```cpp
6 <= 5
```

is false, so the loop terminates.

### 3. Infinite loops

An infinite loop occurs when the condition never becomes false.

Example:

```cpp
while (true)
{
    std::cout << "Running...\n";
}
```

This loop continues indefinitely unless something inside it terminates the loop or the program.

### 4. Common mistake: Forgetting to update the variable

```cpp
int count { 1 };

while (count <= 5)
{
    std::cout << count << '\n';
}
```

Here, `count` never changes.

The loop runs forever.

Always make sure your loop has a way to reach its termination condition.

### 5. Practical example: Sum of numbers

Find the sum of numbers from 1 to 10.

```cpp
#include <iostream>

int main()
{
    int count { 1 };
    int sum { 0 };

    while (count <= 10)
    {
        sum += count;
        ++count;
    }

    std::cout << "Sum: " << sum;

    return 0;
}
```

Output:

```text
Sum: 55
```

---

## 8.9 Do-While Statements

A do-while loop is similar to a while loop.

The main difference is that the body executes before the condition is checked.

Syntax:

```cpp
do
{
    // Code
}
while (condition);
```

Notice the semicolon after the condition.

Example:

```cpp
#include <iostream>

int main()
{
    int count { 1 };

    do
    {
        std::cout << count << '\n';
        ++count;
    }
    while (count <= 5);

    return 0;
}
```

Output:

```text
1
2
3
4
5
```

### Important difference

Consider:

```cpp
int x { 10 };

while (x < 5)
{
    std::cout << "Hello";
}
```

Output: Nothing.

The condition is false before the loop begins.

Now:

```cpp
int x { 10 };

do
{
    std::cout << "Hello";
}
while (x < 5);
```

Output:

```text
Hello
```

Why?

A do-while loop executes its body at least once.

### When should you use it?

Do-while loops are useful when you want the user to perform an action at least once.

Example: A menu.

```cpp
#include <iostream>

int main()
{
    int choice {};

    do
    {
        std::cout << "\n1. Start\n";
        std::cout << "2. Settings\n";
        std::cout << "3. Exit\n";

        std::cout << "Enter choice: ";
        std::cin >> choice;

    }
    while (choice != 3);

    return 0;
}
```

The menu continues until the user selects 3.

---

## 8.10 For Statements

A `for` loop is commonly used when you know how many times you want to repeat something.

Syntax:

```cpp
for (initialization; condition; update)
{
    // Code
}
```

There are three parts:

1. Initialization: Runs once at the beginning.
2. Condition: Checked before every iteration.
3. Update: Runs after each iteration.

Example:

```cpp
#include <iostream>

int main()
{
    for (int i { 1 }; i <= 5; ++i)
    {
        std::cout << i << '\n';
    }

    return 0;
}
```

Output:

```text
1
2
3
4
5
```

### Understanding the loop

```cpp
for (int i { 1 }; i <= 5; ++i)
```

| Part | Purpose |
|---|---|
| `int i { 1 }` | Start at 1 |
| `i <= 5` | Continue while true |
| `++i` | Increase i after each iteration |

### Another example: Multiplication table

```cpp
#include <iostream>

int main()
{
    int number { 5 };

    for (int i { 1 }; i <= 10; ++i)
    {
        std::cout << number << " x " << i
                  << " = " << number * i << '\n';
    }

    return 0;
}
```

Output:

```text
5 x 1 = 5
5 x 2 = 10
5 x 3 = 15
...
5 x 10 = 50
```

### Nested for loops

A loop inside another loop is called a nested loop.

Example:

```cpp
#include <iostream>

int main()
{
    for (int i { 1 }; i <= 3; ++i)
    {
        for (int j { 1 }; j <= 3; ++j)
        {
            std::cout << "* ";
        }

        std::cout << '\n';
    }

    return 0;
}
```

Output:

```text
* * *
* * *
* * *
```

The inner loop completes all its iterations for every iteration of the outer loop.

### Loop comparison

| Loop | Condition checked | Minimum executions |
|---|---|---:|
| `while` | Before execution | 0 |
| `do-while` | After execution | 1 |
| `for` | Before execution | 0 |

### When should you use each?

- `for`: When you know the number of iterations.
- `while`: When repetition depends on a condition.
- `do-while`: When the body must execute at least once.

---

## 8.11 Break and Continue

These statements change the normal execution of loops.

### 1. Break

`break` immediately terminates the nearest enclosing loop or switch statement.

Example:

```cpp
#include <iostream>

int main()
{
    for (int i { 1 }; i <= 10; ++i)
    {
        if (i == 5)
        {
            break;
        }

        std::cout << i << '\n';
    }

    return 0;
}
```

Output:

```text
1
2
3
4
```

When `i` becomes 5, the loop stops completely.

### 2. Continue

`continue` skips the rest of the current iteration and moves to the next iteration.

Example:

```cpp
#include <iostream>

int main()
{
    for (int i { 1 }; i <= 5; ++i)
    {
        if (i == 3)
        {
            continue;
        }

        std::cout << i << '\n';
    }

    return 0;
}
```

Output:

```text
1
2
4
5
```

When `i` becomes 3, that iteration is skipped.

### Difference between break and continue

| `break` | `continue` |
|---|---|
| Exits the loop completely | Skips the current iteration |
| Execution continues after the loop | Execution continues with the next iteration |

### Important: Continue in a for loop

In a `for` loop, `continue` still executes the update expression.

Example:

```cpp
for (int i { 1 }; i <= 5; ++i)
{
    if (i == 3)
    {
        continue;
    }

    std::cout << i << '\n';
}
```

Even when `i == 3`, the `++i` update still happens.

In a `while` loop, however, `continue` jumps to the condition check. If you update the loop variable later in the body, make sure the update isn't accidentally skipped.

---

## 8.12 Halts — Exiting Your Program Early

Sometimes you need to terminate a program before reaching the end of `main()`.

C++ provides functions for this.

### 1. std::exit()

`std::exit()` terminates the program immediately.

Include:

```cpp
#include <cstdlib>
```

Example:

```cpp
#include <iostream>
#include <cstdlib>

int main()
{
    int age { 15 };

    if (age < 18)
    {
        std::cout << "Access denied\n";
        std::exit(0);
    }

    std::cout << "Access granted\n";

    return 0;
}
```

The program terminates when `std::exit(0)` executes.

### What does the number mean?

- `0` usually indicates successful termination.
- A nonzero value generally indicates an error.

### 2. std::abort()

`std::abort()` terminates the program abnormally.

Example:

```cpp
#include <cstdlib>

int main()
{
    std::abort();

    return 0;
}
```

It is generally used when a program encounters a serious unrecoverable situation.

### 3. Difference between return, exit and abort

| Method | Purpose |
|---|---|
| `return 0;` from main | Normal termination |
| `std::exit(0)` | Normal program termination |
| `std::abort()` | Abnormal termination |

### Important detail

`std::exit()` does not unwind automatic local objects in the way normal function returns do.

It performs normal program termination processing, including calling registered termination functions and destroying static-storage objects.

`std::abort()` does not perform normal cleanup.

**Best practice:** Prefer normal function returns and structured control flow. Avoid using `std::exit()` as a substitute for ordinary error handling.

---

## 8.13 Introduction to Random Number Generation

Many programs need random numbers.

Examples:
- Games
- Simulations
- Statistical experiments
- Password generation
- Testing algorithms

C++ provides random number facilities through the `<random>` library.

### 1. Why not use rand()?

You may see older C++ examples using:

```cpp
#include <cstdlib>

int number { std::rand() };
```

However, `std::rand()` is an older random-number facility.

Modern C++ generally prefers the `<random>` library because it provides better control over random engines and distributions.

### 2. Random engines

A random engine generates a sequence of pseudo-random values.

A pseudo-random number is generated using a mathematical algorithm.

The sequence appears random, but it is determined by an initial value called a seed.

### 3. Random distributions

A distribution maps random engine output into a desired range or pattern.

For example:

```cpp
std::uniform_int_distribution<int> distribution { 1, 6 };
```

This generates integers with a uniform distribution between 1 and 6, inclusive.

### 4. Seed

A seed determines the initial state of a random engine.

If you use the same seed with the same engine, you get the same sequence.

This is useful for debugging and reproducible simulations.

---

## 8.14 Generating Random Numbers Using Mersenne Twister

C++ provides the Mersenne Twister random engine.

The most commonly used version is:

```cpp
std::mt19937
```

It is a pseudo-random number generator with a large internal state.

Include:

```cpp
#include <random>
```

### 1. Creating a random engine

```cpp
#include <iostream>
#include <random>

int main()
{
    std::mt19937 engine { 12345 };

    std::cout << engine() << '\n';

    return 0;
}
```

The seed is `12345`.

Every time you run this program with the same engine type and seed, you get the same sequence.

### 2. Using std::random_device

We can use `std::random_device` to obtain a seed.

```cpp
#include <iostream>
#include <random>

int main()
{
    std::random_device rd;

    std::mt19937 engine { rd() };

    std::cout << engine() << '\n';

    return 0;
}
```

`std::random_device` is commonly used to seed a random engine.

Its implementation may use a nondeterministic source, but this is not guaranteed on every platform.

### 3. Generating a random integer

Use `std::uniform_int_distribution`.

```cpp
#include <iostream>
#include <random>

int main()
{
    std::random_device rd;
    std::mt19937 engine { rd() };

    std::uniform_int_distribution<int> distribution { 1, 6 };

    int dice { distribution(engine) };

    std::cout << "Dice: " << dice << '\n';

    return 0;
}
```

Possible output:

```text
Dice: 4
```

The result can be any integer from 1 to 6, inclusive.

### 4. Generating random floating-point numbers

Use `std::uniform_real_distribution`.

```cpp
#include <iostream>
#include <random>

int main()
{
    std::random_device rd;
    std::mt19937 engine { rd() };

    std::uniform_real_distribution<double> distribution { 0.0, 1.0 };

    std::cout << distribution(engine);

    return 0;
}
```

This generates a floating-point value in the specified interval, conventionally including the lower bound and excluding the upper bound.

### 5. Simulating a dice roll 10 times

```cpp
#include <iostream>
#include <random>

int main()
{
    std::random_device rd;
    std::mt19937 engine { rd() };

    std::uniform_int_distribution<int> dice { 1, 6 };

    for (int i { 0 }; i < 10; ++i)
    {
        std::cout << dice(engine) << '\n';
    }

    return 0;
}
```

Notice that we create the engine and distribution outside the loop.

We reuse them for every roll.

**Important:** Do not recreate and reseed the engine inside every loop iteration.

---

## 8.15 Global Random Numbers (Random.h)

When multiple functions need random numbers, repeatedly creating random engines in every function is unnecessary.

A common solution is to create a shared random engine and helper functions.

LearnCpp introduces a helper header called `Random.h` for this purpose.

The general idea is:

- Create one random engine.
- Seed it once.
- Reuse it whenever a random number is required.
- Provide convenient helper functions.

### Example: Creating your own Random.h

Create a file named `Random.h`.

```cpp
#ifndef RANDOM_H
#define RANDOM_H

#include <random>

namespace Random
{
    inline std::mt19937& engine()
    {
        static std::mt19937 randomEngine { std::random_device{}() };

        return randomEngine;
    }

    inline int get(int min, int max)
    {
        std::uniform_int_distribution<int> distribution { min, max };

        return distribution(engine());
    }

    inline double get(double min, double max)
    {
        std::uniform_real_distribution<double> distribution { min, max };

        return distribution(engine());
    }
}

#endif
```

This is a simple reusable helper, not a copy of the official LearnCpp header.

### Using Random.h

Create `main.cpp`:

```cpp
#include <iostream>
#include "Random.h"

int main()
{
    int dice { Random::get(1, 6) };

    std::cout << "Dice roll: " << dice << '\n';

    double randomValue { Random::get(0.0, 1.0) };

    std::cout << "Random decimal: " << randomValue << '\n';

    return 0;
}
```

Output:

```text
Dice roll: 5
Random decimal: 0.73621
```

Your actual output will vary.

### Why is this useful?

Imagine you are creating a game with:
- Random enemy spawns
- Random damage
- Random loot drops
- Random map generation

Instead of writing random engine setup repeatedly, you can simply call:

```cpp
Random::get(1, 100);
```

This makes your code cleaner and easier to maintain.

**Security note:** Mersenne Twister is suitable for simulations and games, not cryptographic secrets or security-sensitive random tokens.

---



