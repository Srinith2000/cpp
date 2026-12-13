# Chapter 9: Error Detection and Handling

----

## 9.1 Introduction to Testing Your Code

Testing means running your program with different inputs to check whether it behaves as expected.

A program compiling successfully does **not** mean it is correct.

For example:

```cpp
#include <iostream>

int main()
{
    int a{10};
    int b{5};

    std::cout << a - b << '\n';
}
```

Suppose we intended to add the numbers but accidentally used subtraction.

- The program compiles.
- The program runs.
- The program produces an output.
- But the output is incorrect.

This is why we test programs.

### What should we test?

Consider a program that calculates the average of two numbers.

| Test | Input | Expected result |
|---|---|---|
| Normal values | 10, 20 | 15 |
| Same values | 5, 5 | 5 |
| Negative values | -4, 6 | 1 |
| Zero values | 0, 0 | 0 |

A **test case** is a specific input and the expected result for that input.

### Types of testing

**1. Unit testing**

Testing one small part of a program independently.

Example: testing a function that calculates damage.

```cpp
int calculateDamage(int attack, int defense)
{
    return attack - defense;
}
```

We can test this function using different values.

**2. Integration testing**

Testing whether multiple parts of a program work correctly together.

Example: checking whether the player attack function correctly updates the goblin's health.

**3. Regression testing**

Testing previously working functionality again after making changes.

Example: you add a new inventory system to Shadow Realms. You should check whether the old combat system still works.

### Important testing habits

- Test normal inputs.
- Test boundary values.
- Test invalid inputs.
- Test unusual situations.
- Test again after changing code.

---

## 9.2 Code Coverage

Code coverage measures how much of your program's code gets executed when you run your tests.

Consider:

```cpp
#include <iostream>

int main()
{
    int health{50};

    if (health > 0)
    {
        std::cout << "Player is alive\n";
    }
    else
    {
        std::cout << "Player is dead\n";
    }

    return 0;
}
```

If we test only with `health = 50`, the first branch executes.

The `else` branch is never tested.

### Types of code coverage

**1. Statement coverage**

Measures whether each statement in the code has been executed.

**2. Branch coverage**

Measures whether each possible branch of a decision has been executed.

For an `if-else`, we should test both outcomes.

### Does 100% code coverage mean no bugs?

No!

Imagine this function:

```cpp
int add(int a, int b)
{
    return a - b; // Bug!
}
```

A test could execute every statement in this function, giving full statement coverage, but the function is still incorrect.

**Remember:** Code coverage tells us what code was executed, not whether the code was correct.

---

## 9.3 Common Semantic Errors in C++

A semantic error is an error in the meaning or logic of a program.

Your code might compile successfully but still produce the wrong result.

### 1. Syntax errors

These occur when you break C++ language rules.

```cpp
int main()
{
    std::cout << "Hello"
}
```

The semicolon is missing.

The compiler reports an error.

### 2. Semantic errors

These occur when the code is valid C++ but does something incorrect.

```cpp
int main()
{
    int health{100};
    int damage{20};

    health = health + damage; // Incorrect logic
}
```

We intended to decrease health, but accidentally increased it.

The compiler cannot know what we intended.

### 3. Runtime errors

These occur while the program is executing.

For example:

```cpp
int main()
{
    int a{10};
    int b{0};

    int result{a / b};
}
```

Integer division by zero has undefined behavior in C++.

### Summary

| Error | Meaning | Example |
|---|---|---|
| Syntax error | Violates C++ grammar | Missing semicolon |
| Semantic error | Incorrect program logic | Adding damage instead of subtracting |
| Runtime error | Problem occurs during execution | Invalid memory access |

A compiler catches many syntax and type errors, but it cannot detect every logic mistake.

---

## 9.4 Detecting and Handling Errors

A good program should detect problems and respond appropriately instead of blindly continuing.

There are several ways to handle errors.

### 1. Return values

A function can return a value that indicates whether an operation succeeded.

Example:

```cpp
#include <iostream>

int divide(int a, int b)
{
    if (b == 0)
    {
        return -1;
    }

    return a / b;
}

int main()
{
    int result{divide(10, 2)};

    if (result == -1)
    {
        std::cout << "Division failed\n";
    }
    else
    {
        std::cout << "Result: " << result << '\n';
    }
}
```

Here, `-1` represents failure.

However, this approach is only safe if `-1` cannot also be a valid result.

For example, a division function might legitimately return a negative number. In such cases, a special error value can become ambiguous.

Later, you will learn about `std::optional` and exceptions, which provide more flexible error-handling approaches.

### 2. Outputting error messages

C++ provides `std::cerr` for error messages.

```cpp
#include <iostream>

int main()
{
    int age{-5};

    if (age < 0)
    {
        std::cerr << "Error: Age cannot be negative\n";
        return 1;
    }

    std::cout << "Age: " << age << '\n';

    return 0;
}
```

- `std::cout` is normally used for regular output.
- `std::cerr` is used for error messages.
- `return 0` conventionally indicates successful program termination.
- A non-zero return value conventionally indicates failure.

### 3. Preconditions and postconditions

A **precondition** is something that must be true before a function executes.

A **postcondition** is something that should be true after a function finishes.

Example:

```cpp
int calculateDamage(int attack, int defense)
{
    // Precondition: attack and defense should be non-negative.

    int damage{attack - defense};

    if (damage < 0)
    {
        damage = 0;
    }

    // Postcondition: damage will never be negative.

    return damage;
}
```

These conditions help us define what a function is expected to do.

---

## 9.5 std::cin and Handling Invalid Input

One of the most common beginner mistakes is assuming that the user will always enter valid input.

Consider:

```cpp
#include <iostream>

int main()
{
    int age{};

    std::cout << "Enter your age: ";
    std::cin >> age;

    std::cout << "Your age is " << age << '\n';
}
```

What happens if the user enters:

```text
hello
```

C++ cannot convert `"hello"` into an integer.

The input operation fails, and `std::cin` enters a failure state.

### Understanding cin states

C++ input streams maintain state flags.

| State | Meaning |
|---|---|
| `goodbit` | No error flags are set |
| `failbit` | An input or formatting operation failed |
| `badbit` | A serious stream error occurred |
| `eofbit` | End of input was reached |

You can check whether input failed using:

```cpp
if (!std::cin)
{
    std::cout << "Input failed\n";
}
```

Or:

```cpp
if (std::cin.fail())
{
    std::cout << "Input failed\n";
}
```

### Why does cin need to be reset?

After invalid input, the stream remains in a failed state.

Simply asking for input again will not solve the problem.

We need to:

1. Clear the failure state.
2. Remove the invalid input from the input buffer.
3. Ask the user again.

### std::cin.clear()

Resets the stream's error flags.

```cpp
std::cin.clear();
```

### std::cin.ignore()

Discards characters from the input buffer.

We commonly use:

```cpp
#include <iostream>
#include <limits>

int main()
{
    int age{};

    std::cout << "Enter your age: ";

    std::cin >> age;

    if (!std::cin)
    {
        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid input!\n";
    }
}
```

Let's understand this:

```cpp
std::numeric_limits<std::streamsize>::max()
```

Gets the maximum possible value for `std::streamsize`.

```cpp
std::cin.ignore(max, '\n');
```

Discards characters until it reaches a newline or has discarded the maximum number of characters.

We use `<limits>` to access `std::numeric_limits`.

### Building a retry loop

We can combine everything into a loop.

```cpp
#include <iostream>
#include <limits>

int main()
{
    int age{};

    while (true)
    {
        std::cout << "Enter your age: ";
        std::cin >> age;

        if (std::cin)
        {
            break;
        }

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid input. Try again.\n";
    }

    std::cout << "Your age is " << age << '\n';

    return 0;
}
```

Now, if the user enters text instead of a number, the program asks again.

However, this version checks whether extraction succeeded. It does not reject every extra character after a valid number. For example, `20abc` can still be read as the integer `20`.

### Strict input validation using getline and stringstream

If we want the entire input line to contain only a valid integer, we can use `std::getline` and `std::istringstream`.

```cpp
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    int age{};
    std::string input;

    while (true)
    {
        std::cout << "Enter your age: ";
        std::getline(std::cin, input);

        std::istringstream stream{input};

        if (stream >> age)
        {
            stream >> std::ws;

            if (stream.eof() && age >= 0)
            {
                break;
            }
        }

        std::cout << "Invalid age. Try again.\n";
    }

    std::cout << "Your age is " << age << '\n';

    return 0;
}
```

Important functions:

- `std::getline()` reads an entire line.
- `std::istringstream` allows us to extract values from a string.
- `std::ws` consumes whitespace.
- `stream.eof()` checks whether we reached the end of the input string.

This rejects inputs such as `20abc`, `hello`, and negative ages.

**When to use which approach?**

- Use `std::cin.clear()` and `std::cin.ignore()` to understand and recover from stream failures.
- Use `std::getline()` with `std::istringstream` when you want strict validation of the entire input line.

---

## 9.6 Assert and static_assert

Assertions help us check assumptions in our programs.

There are two important types:

1. `assert`
2. `static_assert`

### 1. assert

`assert` is used to check a condition while the program is running.

It is available through:

```cpp
#include <cassert>
```

Example:

```cpp
#include <cassert>
#include <iostream>

int main()
{
    int health{100};

    assert(health >= 0);

    std::cout << "Health: " << health << '\n';
}
```

If the condition is true, the program continues.

If the condition is false, the program reports an assertion failure and terminates.

Example:

```cpp
#include <cassert>

int main()
{
    int health{-10};

    assert(health >= 0);
}
```

The assertion fails because health is negative.

### When should you use assert?

Use it when checking assumptions that should always be true if your program is written correctly.

For example:

```cpp
int calculateAverage(int total, int count)
{
    assert(count > 0);

    return total / count;
}
```

The function assumes that `count` is greater than zero.

An assertion can help catch a programming mistake that violates that assumption.

### Important: assert can be disabled

If the macro `NDEBUG` is defined before including `<cassert>`, assertions are disabled.

This is commonly the case in release builds.

Therefore, **never use assert to validate normal user input or handle recoverable errors.**

For example, this is a bad idea:

```cpp
assert(age >= 0);
```

if the user is entering their age.

The user might make a mistake, and the program should handle it gracefully instead of terminating.

### 2. static_assert

`static_assert` checks a condition at compile time.

If the condition is false, compilation fails.

Example:

```cpp
static_assert(10 > 5);
```

This succeeds because the condition is true.

Another example:

```cpp
static_assert(sizeof(int) >= 2);
```

This checks that an integer occupies at least two bytes.

You can also provide an error message:

```cpp
static_assert(sizeof(int) >= 2, "int is too small!");
```

In C++17 and later, the message is optional.

### Runtime assert vs compile-time static_assert

| Feature | assert | static_assert |
|---|---|---|
| When checked | Runtime | Compile time |
| Header | `<cassert>` | Language feature |
| Can terminate program | Yes | Compilation fails instead |
| Can be disabled using NDEBUG | Yes | No |
| Main purpose | Check runtime assumptions | Check compile-time conditions |

### Quick example

```cpp
#include <cassert>
#include <iostream>

constexpr int MAX_HEALTH{100};

static_assert(MAX_HEALTH > 0);

int main()
{
    int health{100};

    assert(health >= 0);

    std::cout << "Game started!\n";
}
```

Here:

- `static_assert` checks the maximum health before the program runs.
- `assert` checks the player's health while the program runs.

---

