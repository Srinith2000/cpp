# Chapter 3 — Debugging C++ Programs


---

## 3.1 Syntax and Semantic Errors

When writing C++ programs, errors are inevitable.

There are different types of errors.

### 1. Syntax Errors

A syntax error occurs when code violates C++ language grammar or rules.

Example:

```cpp
#include <iostream>

int main()
{
    std::cout << "Hello World"
    return 0;
}
```

**Problem:** Missing semicolon after the output statement.

Correct code:

```cpp
#include <iostream>

int main()
{
    std::cout << "Hello World";
    return 0;
}
```

Syntax errors are generally detected during compilation.

### 2. Semantic Errors

A semantic error occurs when code is syntactically valid but does not do what the programmer intended.

Example:

```cpp
#include <iostream>

int main()
{
    int length{ 10 };
    int width{ 5 };

    int area{ length + width };

    std::cout << area;

    return 0;
}
```

The program compiles, but the area calculation is incorrect.

Correct version:

```cpp
int area{ length * width };
```

### 3. Runtime Errors

Runtime errors occur while a program is executing.

Example:

```cpp
int main()
{
    int x{ 10 };
    int y{ 0 };

    int result{ x / y };

    return 0;
}
```

Integer division by zero has undefined behavior in C++.

### 4. Logic Errors

A logic error occurs when the program runs but produces an incorrect result because the algorithm or logic is wrong.

Example:

```cpp
int main()
{
    int marks{ 85 };

    if (marks > 90)
    {
        std::cout << "Excellent";
    }
    else
    {
        std::cout << "Needs improvement";
    }

    return 0;
}
```

If the intended condition was to classify 85 as excellent, the condition is incorrect.

### Quick comparison

| Error | Meaning |
|---|---|
| Syntax | Violates C++ grammar |
| Semantic | Code does not express the intended meaning |
| Runtime | Problem occurs during execution |
| Logic | Program produces an incorrect result |

---

## 3.2 The Debugging Process

**Debugging** is the process of identifying, understanding, and fixing problems in a program.

A good debugging process is systematic.

### Step 1: Reproduce the problem

Run the program and observe the incorrect behavior.

Try to identify the exact input or situation that causes it.

### Step 2: Identify the expected behavior

Ask yourself:

- What should the program do?
- What output did I expect?
- What output did I actually get?

### Step 3: Narrow down the problem

Find the section of code responsible for the incorrect behavior.

Avoid changing random lines.

### Step 4: Identify the root cause

Understand why the error occurs.

Do not just fix the visible symptom.

### Step 5: Apply a fix

Change the code to correct the underlying issue.

### Step 6: Test again

Run the program with:

- The original input that caused the bug.
- Normal inputs.
- Edge cases.
- Invalid inputs, where relevant.

### Example

Suppose a program calculates the average of two numbers.

```cpp
#include <iostream>

int main()
{
    int a{ 10 };
    int b{ 20 };

    int average{ a + b / 2 };

    std::cout << average << '\n';

    return 0;
}
```

Expected result: `15`

Actual result: `20`

**Why?**

Division has higher precedence than addition.

So the expression becomes:

```cpp
10 + (20 / 2)
```

Result:

```text
20
```

Correct code:

```cpp
int average{ (a + b) / 2 };
```

Now the result is:

```text
15
```

---

## 3.3 Basic Debugging Tactics

Before using an advanced debugger, you can use simple techniques to understand what your program is doing.

### 1. Code inspection

Read the code carefully.

Check:

- Variable names.
- Conditions.
- Loops.
- Function calls.
- Arithmetic operations.
- Return statements.

Try to understand the program's execution manually.

### 2. Print debugging

Use `std::cout` to display variable values and understand program flow.

Example:

```cpp
#include <iostream>

int main()
{
    int health{ 100 };
    int damage{ 25 };

    std::cout << "Initial health: " << health << '\n';

    health -= damage;

    std::cout << "Health after attack: " << health << '\n';

    return 0;
}
```

Output:

```text
Initial health: 100
Health after attack: 75
```

You can add print statements around suspicious sections of code.

### 3. Commenting out code

Temporarily disable a section of code to check whether it is responsible for the problem.

```cpp
// calculateDamage();
```

If the problem disappears, investigate that section.

Do not use this as a permanent fix.

### 4. Testing with different inputs

Test boundary values and unusual inputs.

For example, if a function accepts a number:

- `0`
- `1`
- A negative number
- A large number

Different inputs can expose bugs that ordinary inputs do not reveal.

### 5. Check assumptions

Ask yourself:

- Is this variable holding the value I expect?
- Is this condition actually true?
- Is the loop running the expected number of times?
- Is this function returning the correct value?

Never assume your code behaves as intended. Verify it.

---

## 3.4 More Debugging Tactics

Some bugs are difficult to locate because they occur far away from where the incorrect result appears.

Here are additional techniques.

### 1. Reduce the problem

Try to create a smaller version of the program that still reproduces the bug.

This makes the problem easier to understand.

### 2. Divide and conquer

If a large section of code contains a bug:

1. Check one part of the code.
2. Determine whether the bug is present there.
3. Narrow down the suspicious section.
4. Repeat until you find the cause.

### 3. Use assertions

An assertion checks whether a condition is true.

C++ provides the `assert()` macro through the `<cassert>` header.

Example:

```cpp
#include <iostream>
#include <cassert>

int main()
{
    int health{ 100 };

    assert(health >= 0);

    health -= 20;

    assert(health >= 0);

    std::cout << health << '\n';

    return 0;
}
```

If an assertion fails, the program terminates and reports the failed condition.

Assertions are useful for checking assumptions during development.

**Important:** Assertions are normally disabled when `NDEBUG` is defined. Do not use assertions to validate ordinary user input or perform essential program operations.

### 4. Check compiler warnings

Compiler warnings can identify suspicious code even when the program compiles successfully.

For GCC and MinGW, useful options include:

```bash
-Wall -Wextra -Wpedantic
```

These enable several useful warning categories.

Warnings are not necessarily errors, but they should be investigated.

---

## 3.5 More About the Integrated Debugger

A debugger is a tool that lets you inspect a program while it is running.

Instead of guessing what happens, you can pause execution and examine the program's state.

An IDE such as CLion provides an integrated debugger.

### What can a debugger do?

- Pause program execution.
- Execute code one line at a time.
- Inspect variable values.
- Follow function calls.
- Examine the call stack.
- Find where a program behaves unexpectedly.

### Debugger vs normal execution

**Normal execution:**

```text
Start program
     |
Execute code
     |
Program finishes
```

**Debugging:**

```text
Start program
     |
Pause at breakpoint
     |
Inspect variables
     |
Execute one line
     |
Inspect again
     |
Continue execution
```

A debugger gives you much more control over execution.

---

## 3.6 Using the Debugger — Running and Breakpoints

### What is a breakpoint?

A breakpoint tells the debugger to pause execution at a particular line.

Example:

```cpp
#include <iostream>

int main()
{
    int health{ 100 };
    int damage{ 25 };

    health -= damage;

    std::cout << health << '\n';

    return 0;
}
```

You can place a breakpoint on:

```cpp
health -= damage;
```

When the debugger reaches that line, execution pauses.

### How to set a breakpoint in CLion

1. Open your `.cpp` file.
2. Find the line where you want execution to pause.
3. Click in the gutter beside the line number.
4. A red breakpoint marker should appear.
5. Select the Debug configuration.
6. Start debugging.

### Why use breakpoints?

Suppose the program is producing an incorrect result.

You can pause before the calculation and inspect the variables.

This helps you determine whether:

- The input is wrong.
- A variable was modified unexpectedly.
- The calculation is incorrect.
- The function received incorrect arguments.

### Important

A breakpoint normally pauses execution before the selected line executes.

---

## 3.7 Using the Debugger — Watching Variables

When debugging, you need to inspect variables.

A debugger allows you to watch their values as the program executes.

### Example

```cpp
#include <iostream>

int main()
{
    int health{ 100 };
    int damage{ 20 };

    health -= damage;

    damage += 10;

    health -= damage;

    std::cout << health << '\n';

    return 0;
}
```

Expected execution:

| Step | Health | Damage |
|---|---:|---:|
| Initial values | 100 | 20 |
| First subtraction | 80 | 20 |
| Increase damage | 80 | 30 |
| Second subtraction | 50 | 30 |

### Watching variables in CLion

When the debugger pauses:

1. Open the Variables panel.
2. Find the variable you want to inspect.
3. Observe its current value.
4. You can also add expressions to the Watches panel.

For example:

```cpp
health
damage
health - damage
```

The debugger can evaluate these expressions while execution is paused.

### Why is this useful?

Suppose your program prints `50`, but you expected `60`.

By inspecting the values after each operation, you can identify where the unexpected change occurred.

---

## 3.8 Using the Debugger — The Call Stack

A **call stack** shows the sequence of active function calls.

Whenever a function is called, a stack frame is created for that function.

When the function returns, its stack frame is removed.

### Example

```cpp
#include <iostream>

void functionC()
{
    std::cout << "Inside C\n";
}

void functionB()
{
    functionC();
}

void functionA()
{
    functionB();
}

int main()
{
    functionA();

    return 0;
}
```

### Function call sequence

```text
main()
  |
  v
functionA()
  |
  v
functionB()
  |
  v
functionC()
```

When execution is paused inside `functionC()`, the call stack shows the chain of active function calls.

Conceptually:

```text
functionC()
functionB()
functionA()
main()
```

The exact display format depends on the debugger.

### Why is the call stack useful?

Imagine a large project with hundreds of functions.

A bug appears inside `functionC()`.

The call stack helps you understand:

- Which function called `functionC()`.
- Which function called that function.
- How execution reached the problematic code.

This is especially useful when debugging complex programs.

---

## 3.9 Finding Issues Before They Become Problems

The best debugging strategy is to prevent bugs whenever possible.

### 1. Use meaningful variable names

Bad:

```cpp
int x{ 100 };
int y{ 20 };
```

Better:

```cpp
int playerHealth{ 100 };
int enemyDamage{ 20 };
```

### 2. Keep functions small

A function should ideally perform one clear task.

Smaller functions are easier to test and debug.

### 3. Initialize variables

Avoid reading variables before assigning them a meaningful value.

Bad:

```cpp
int health;
std::cout << health;
```

Better:

```cpp
int health{ 100 };
std::cout << health;
```

### 4. Use compiler warnings

Enable useful warnings during development.

For GCC:

```bash
-Wall -Wextra -Wpedantic
```

### 5. Test edge cases

Do not only test the normal situation.

For a division function, test:

- Positive numbers.
- Negative numbers.
- Zero numerator.
- Zero denominator.

The last case must be handled before performing integer or floating-point division as appropriate.

### 6. Use assertions

Assertions can help detect incorrect assumptions during development.

```cpp
#include <cassert>

int calculateHealth(int damage)
{
    int health{ 100 };

    assert(damage >= 0);

    return health - damage;
}
```

### 7. Avoid unnecessary complexity

Write code that is easy to read and understand.

Clear code is easier to debug than unnecessarily complicated code.

---
