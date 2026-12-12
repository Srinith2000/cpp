# Chapter 2 — C++ Basics: Functions and Files


---

## 2.1 Introduction to Functions

### What is a function?

A **function** is a reusable block of code designed to perform a particular task.

Instead of writing the same code repeatedly, we can write it once inside a function and call it whenever needed.

### Basic syntax

```cpp
returnType functionName()
{
    // statements
}
```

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
    greet();

    return 0;
}
```

**Output:**
```text
Hello!
Hello!
```

### Important terms

- **Function definition:** The actual implementation of a function.
- **Function call:** Executing a function.
- **Return type:** The type of value a function gives back.
- **Function name:** The identifier used to call the function.

A function executes only when it is called.

---

## 2.2 Function Return Values

A function can calculate something and send the result back to the code that called it.

We use the `return` statement for this.

### Example

```cpp
#include <iostream>

int add()
{
    return 10 + 20;
}

int main()
{
    int result{ add() };

    std::cout << result << '\n';

    return 0;
}
```

**Output:**
```text
30
```

### Understanding `return`

```cpp
int add()
{
    return 10 + 20;
}
```

- `int` means the function returns an integer.
- `add` is the function name.
- `return 10 + 20` sends the value `30` back to the caller.

### Returning a value ends the function

```cpp
int calculate()
{
    return 10;

    std::cout << "This will never execute\n";
}
```

Once `return` executes, the function ends immediately.

### Return type must match the returned value

```cpp
int getNumber()
{
    return 25;
}
```

A function declared with `int` should return an appropriate integer value.

**Important:** Reaching the end of a non-void function without returning a value is generally undefined behavior if the returned value is used. The special case is `main()`, which implicitly returns `0` when execution reaches its end.

---

## 2.3 Void Functions

Sometimes a function performs an action but does not need to return a value.

For this, we use `void`.

### Example

```cpp
#include <iostream>

void printMessage()
{
    std::cout << "Learning C++!\n";
}

int main()
{
    printMessage();

    return 0;
}
```

**Output:**
```text
Learning C++!
```

### Difference between `int` and `void`

```cpp
int getAge()
{
    return 19;
}
```

This function returns an integer.

```cpp
void displayAge()
{
    std::cout << "Age: 19\n";
}
```

This function displays something but returns nothing.

### Early return in a void function

A `void` function can use `return;` to exit early.

```cpp
void checkNumber(int number)
{
    if (number < 0)
    {
        std::cout << "Negative number\n";
        return;
    }

    std::cout << "Non-negative number\n";
}
```

The `return;` statement exits the function without returning a value.

---

## 2.4 Function Parameters and Arguments

Functions become more useful when we can give them input.

We do this using **parameters**.

### Example

```cpp
#include <iostream>

int add(int a, int b)
{
    return a + b;
}

int main()
{
    int result{ add(10, 20) };

    std::cout << result << '\n';

    return 0;
}
```

**Output:**
```text
30
```

### Parameters vs Arguments

```cpp
int add(int a, int b)
```

- `a` and `b` are **parameters**.
- They are variables declared in the function's parameter list.

```cpp
add(10, 20);
```

- `10` and `20` are **arguments**.
- They are the actual values passed into the function.

### Multiple parameters

```cpp
#include <iostream>

int multiply(int a, int b)
{
    return a * b;
}

int main()
{
    std::cout << multiply(5, 4) << '\n';

    return 0;
}
```

**Output:**
```text
20
```

### Parameters have types

```cpp
double calculateArea(double length, double width)
{
    return length * width;
}
```

Both parameters are `double`, so the function accepts floating-point values.

### Key points

- A function can have zero or more parameters.
- Each parameter has a data type.
- Arguments are supplied when calling the function.
- The arguments are used to initialize the function's parameters.

---

## 2.5 Introduction to Local Scope

**Scope** determines where a variable can be accessed.

A variable declared inside a function has **local scope**.

### Example

```cpp
#include <iostream>

void display()
{
    int number{ 10 };

    std::cout << number << '\n';
}

int main()
{
    display();

    return 0;
}
```

The variable `number` can only be accessed inside `display()`.

### Accessing a local variable outside its function

```cpp
void display()
{
    int number{ 10 };
}

int main()
{
    std::cout << number; // Error
}
```

This produces a compilation error because `number` is not accessible inside `main()`.

### Different functions can have variables with the same name

```cpp
#include <iostream>

void functionA()
{
    int value{ 10 };
    std::cout << value << '\n';
}

void functionB()
{
    int value{ 20 };
    std::cout << value << '\n';
}

int main()
{
    functionA();
    functionB();

    return 0;
}
```

**Output:**
```text
10
20
```

These are two separate local variables.

### Lifetime of local variables

A local variable is created when execution reaches its declaration and is destroyed when its enclosing block finishes executing.

For example:

```cpp
void test()
{
    int x{ 10 };

} // x is destroyed here
```

---

## 2.6 Why Functions Are Useful

Functions help us organize programs and make code easier to understand.

### 1. Reusability

Write code once and call it multiple times.

```cpp
void greet()
{
    std::cout << "Hello!\n";
}
```

### 2. Avoid repetition

Instead of copying the same calculation everywhere, create a function.

```cpp
int square(int number)
{
    return number * number;
}
```

### 3. Modularity

Divide a large program into smaller parts.

For example, a calculator could have:

```cpp
int add(int a, int b);
int subtract(int a, int b);
int multiply(int a, int b);
int divide(int a, int b);
```

Each function handles one task.

### 4. Easier debugging

If a calculation is incorrect, you can inspect the function responsible for it instead of searching through one massive `main()`.

### Good function design

A good function should:

- Perform one clear task.
- Have a meaningful name.
- Avoid unnecessary complexity.
- Accept only the inputs it needs.
- Return a result when appropriate.

**My understanding:** Functions help us move from writing a single long program to designing a program made of smaller components.

---

## 2.7 Forward Declarations and Definitions

C++ normally needs to know about a function before it is called.

There are two important concepts:

1. Function declaration.
2. Function definition.

### Function definition

The definition contains the actual implementation.

```cpp
int add(int a, int b)
{
    return a + b;
}
```

### Function declaration / forward declaration

A declaration tells the compiler that a function exists.

```cpp
int add(int a, int b);
```

Notice the semicolon at the end.

### Why do we need forward declarations?

Consider this program:

```cpp
#include <iostream>

int main()
{
    std::cout << add(10, 20) << '\n';

    return 0;
}

int add(int a, int b)
{
    return a + b;
}
```

This causes a compilation error because `add()` has not been declared before it is called.

### Correct approach

```cpp
#include <iostream>

int add(int a, int b); // Forward declaration

int main()
{
    std::cout << add(10, 20) << '\n';

    return 0;
}

int add(int a, int b)
{
    return a + b;
}
```

Now the compiler knows about `add()` before reaching the function call.

### Important rules

- A declaration ends with a semicolon.
- A definition contains the function body.
- A declaration must match the definition.
- Parameter names can be omitted in a declaration.

For example, both declarations are valid:

```cpp
int add(int a, int b);
int add(int, int);
```

---

## 2.8 Programs with Multiple Code Files

So far, we have written all our code in one `.cpp` file.

Real projects usually contain multiple source files.

This makes programs easier to organize and maintain.

### Example project structure

```text
MyProject/
│
├── CMakeLists.txt
├── main.cpp
└── math.cpp
```

### main.cpp

```cpp
#include <iostream>

int add(int a, int b);

int main()
{
    std::cout << add(10, 20) << '\n';

    return 0;
}
```

### math.cpp

```cpp
int add(int a, int b)
{
    return a + b;
}
```

### What happens when we build?

The build process broadly involves:

1. The compiler compiles each `.cpp` file into an object file.
2. The linker combines the required object files and libraries.
3. An executable program is produced.

Conceptually:

```text
main.cpp  ---> main.o  ---
                         \
                          ---> Linker ---> Executable
                         /
math.cpp  ---> math.o  ---
```

### Important concepts

**Compiler:** Translates source code into object code.

**Object file:** Contains compiled code that has not yet been linked into the final executable.

**Linker:** Combines object files and required libraries and resolves references between them.

### Why separate files?

- Better organization.
- Easier maintenance.
- Multiple people can work on different parts.
- Reusable components.
- Faster incremental builds in suitable build systems.

### CLion note

In a CLion project using CMake, make sure every `.cpp` file is included in the executable target.

For example:

```cmake
cmake_minimum_required(VERSION 3.20)

project(MyProject)

set(CMAKE_CXX_STANDARD 23)

add_executable(MyProject
    main.cpp
    math.cpp
)
```

If `math.cpp` is not included in the target, the linker may report an undefined reference to `add()`.

---

## 2.9 Naming Collisions and Namespaces

A **naming collision** occurs when two identifiers with the same name conflict in a scope where they cannot coexist.

### Example

```cpp
int value{ 10 };
int value{ 20 }; // Error
```

We cannot define two variables with the same name in the same scope.

Namespaces help organize names and prevent many such collisions.

### What is a namespace?

A namespace is a named scope that contains identifiers such as variables and functions.

### Example

```cpp
#include <iostream>

namespace first
{
    int value{ 10 };
}

namespace second
{
    int value{ 20 };
}

int main()
{
    std::cout << first::value << '\n';
    std::cout << second::value << '\n';

    return 0;
}
```

**Output:**
```text
10
20
```

### Scope resolution operator `::`

The `::` operator is called the **scope resolution operator**.

It tells C++ which namespace an identifier belongs to.

```cpp
first::value
second::value
```

### The std namespace

The C++ standard library places its names inside the `std` namespace.

For example:

```cpp
std::cout
std::cin
std::string
```

This is why we write:

```cpp
std::cout << "Hello\n";
```

### Why avoid `using namespace std;`?

You might have seen:

```cpp
using namespace std;
```

This allows names from `std` to be used without writing `std::`.

However, it can introduce naming collisions, especially in larger projects.

Prefer:

```cpp
std::cout << "Hello\n";
```

This makes it clear where the identifier comes from.

---

## 2.10 Introduction to the Preprocessor

The **preprocessor** is a stage of compilation that processes preprocessing directives before normal compilation.

Preprocessor directives begin with `#`.

### Example

```cpp
#include <iostream>
```

This tells the preprocessor to include the contents of the specified header according to the include mechanism.

### Common preprocessing directives

| Directive | Purpose |
|---|---|
| `#include` | Includes a header file |
| `#define` | Defines a macro |
| `#ifdef` | Checks whether a macro is defined |
| `#ifndef` | Checks whether a macro is not defined |
| `#endif` | Ends a conditional preprocessing block |

### Example using a macro

```cpp
#include <iostream>

#define MAX_HEALTH 100

int main()
{
    std::cout << MAX_HEALTH << '\n';

    return 0;
}
```

**Output:**
```text
100
```

The preprocessor replaces occurrences of the macro name with its replacement text.

**Note:** In modern C++, prefer `constexpr` for ordinary constants instead of using macros.

```cpp
constexpr int MAX_HEALTH{ 100 };
```

---

## 2.11 Header Files

Header files allow us to share declarations between multiple source files.

A header file usually has the `.h` or `.hpp` extension.

### Why do we need header files?

Imagine a project with:

- `main.cpp`
- `math.cpp`
- `math.h`

Instead of writing the declaration of `add()` manually in every source file, we can place it in `math.h`.

### Project structure

```text
MyProject/
│
├── CMakeLists.txt
├── main.cpp
├── math.cpp
└── math.h
```

### math.h

```cpp
#ifndef MATH_H
#define MATH_H

int add(int a, int b);

#endif
```

### math.cpp

```cpp
#include "math.h"

int add(int a, int b)
{
    return a + b;
}
```

### main.cpp

```cpp
#include <iostream>
#include "math.h"

int main()
{
    std::cout << add(10, 20) << '\n';

    return 0;
}
```

**Output:**
```text
30
```

### Angle brackets vs quotation marks

```cpp
#include <iostream>
```

Typically used for standard library or configured system headers.

```cpp
#include "math.h"
```

Typically used for project headers. The compiler searches the appropriate local include locations first.

### Important concept

A common organization is:

- Header file (`.h`): declarations.
- Source file (`.cpp`): definitions and implementations.

This is a convention, not an absolute rule. Some C++ code is written entirely in headers, especially templates and small inline functions.

---

## 2.12 Header Guards

Imagine that the same header file gets included multiple times in a program.

This can cause problems, such as duplicate definitions.

**Header guards** prevent a header's contents from being processed more than once in the same translation unit.

### Example without header guards

Suppose `math.h` is included multiple times.

Repeated declarations are often allowed, but repeated definitions of certain entities can cause compilation errors.

### Using header guards

```cpp
#ifndef MATH_H
#define MATH_H

int add(int a, int b);

#endif
```

### Understanding each line

**1. `#ifndef MATH_H`**

Checks whether `MATH_H` has not been defined.

**2. `#define MATH_H`**

Defines the macro `MATH_H`.

**3. Header contents**

The declarations are processed only if the macro was not already defined.

**4. `#endif`**

Ends the conditional preprocessing block.

If the header is included again in the same translation unit, `MATH_H` is already defined, so the contents are skipped.

### Alternative: `#pragma once`

Many modern compilers support:

```cpp
#pragma once

int add(int a, int b);
```

This is a simpler alternative to traditional header guards.

**Remember:** `#pragma once` is widely supported but is not part of the formal C++ standard. Traditional header guards are standard preprocessing directives.

---

## 2.13 How to Design Your First Programs

Before writing code, understand the problem.

A common beginner mistake is immediately opening `main.cpp` and starting to code without planning.

A better approach is to break the problem into smaller tasks.

### Step 1: Understand the problem

What exactly should the program do?

Example: Create a calculator that adds, subtracts, multiplies, and divides two numbers.

### Step 2: Identify inputs

What information does the program need?

- First number.
- Second number.
- Operation.

### Step 3: Identify outputs

What should the program display?

- Addition result.
- Subtraction result.
- Multiplication result.
- Division result.

### Step 4: Break the problem into functions

```cpp
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
```

Each function performs one operation.

### Step 5: Decide how to organize files

```text
Calculator/
│
├── CMakeLists.txt
├── main.cpp
├── calculator.cpp
└── calculator.h
```

### Step 6: Implement and test

Write one function at a time.

Test each function before combining everything into the final program.

### Example implementation

**calculator.h**

```cpp
#ifndef CALCULATOR_H
#define CALCULATOR_H

double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);

#endif
```

**calculator.cpp**

```cpp
#include "calculator.h"

double add(double a, double b)
{
    return a + b;
}

double subtract(double a, double b)
{
    return a - b;
}

double multiply(double a, double b)
{
    return a * b;
}

double divide(double a, double b)
{
    return a / b;
}
```

**main.cpp**

```cpp
#include <iostream>
#include "calculator.h"

int main()
{
    double a{ 10 };
    double b{ 5 };

    std::cout << "Addition: " << add(a, b) << '\n';
    std::cout << "Subtraction: " << subtract(a, b) << '\n';
    std::cout << "Multiplication: " << multiply(a, b) << '\n';

    if (b != 0)
    {
        std::cout << "Division: " << divide(a, b) << '\n';
    }

    return 0;
}
```

**Output:**
```text
Addition: 15
Subtraction: 5
Multiplication: 50
Division: 2
```

---


