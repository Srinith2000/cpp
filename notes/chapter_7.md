

# Chapter 7 — Scope, Duration, and Linkage

---
## 7.1 Compound Statements (Blocks)

A compound statement is a group of statements enclosed inside curly braces `{ }`.

It is also called a **block**.

```cpp
#include <iostream>

int main()
{
    {
        int x { 10 };
        int y { 20 };

        std::cout << x + y << '\n';
    }

    return 0;
}
```

Output:

```text
30
```

Blocks are commonly used in:
- Functions
- `if` statements
- Loops
- Standalone scopes

### Nested blocks

A block inside another block is called a nested block.

```cpp
#include <iostream>

int main()
{
    int outer { 10 };

    {
        int inner { 20 };

        std::cout << outer << '\n';
        std::cout << inner << '\n';
    }

    std::cout << outer << '\n';

    // std::cout << inner; // Error!

    return 0;
}
```

Why does this happen?

- The inner block can access variables declared in the outer block.
- The outer block cannot access variables declared inside the inner block.
- When the inner block ends, its local variables go out of scope.

**Remember:** A variable declared inside a block is generally accessible from its declaration until the end of that block.

---

## 7.2 User-Defined Namespaces and the Scope Resolution Operator

Imagine two programmers create functions with the same name.

```cpp
void print()
{
    std::cout << "Hello";
}
```

Another library also has a function called `print()`.

This can cause naming conflicts.

C++ solves this problem using **namespaces**.

### 1. What is a namespace?

A namespace is a named scope that contains identifiers such as variables, functions and classes.

Example:

```cpp
#include <iostream>

namespace First
{
    void print()
    {
        std::cout << "First namespace\n";
    }
}

namespace Second
{
    void print()
    {
        std::cout << "Second namespace\n";
    }
}

int main()
{
    First::print();
    Second::print();

    return 0;
}
```

Output:

```text
First namespace
Second namespace
```

Both functions have the same name, but they belong to different namespaces.

### 2. Scope resolution operator `::`

The `::` operator is called the scope resolution operator.

It tells C++ where to find an identifier.

Syntax:

```cpp
namespaceName::identifier
```

Example:

```cpp
First::print();
```

This means:

Find the function named `print` inside the namespace `First`.

### 3. The global namespace

Every program has a global namespace.

Anything declared outside a namespace or function belongs to the global namespace.

You can access the global namespace explicitly using `::`.

```cpp
#include <iostream>

int value { 100 };

int main()
{
    int value { 50 };

    std::cout << value << '\n';   // 50
    std::cout << ::value << '\n'; // 100

    return 0;
}
```

`::value` explicitly accesses the global variable.

### 4. The std namespace

You have already used namespaces throughout C++.

```cpp
std::cout
std::cin
std::string
std::vector
```

All these identifiers belong to the `std` namespace.

That is why we write `std::cout` instead of simply `cout`.

---

## 7.3 Local Variables

A local variable is a variable declared inside a function or block.

```cpp
#include <iostream>

void greet()
{
    int age { 20 };

    std::cout << age << '\n';
}

int main()
{
    greet();

    return 0;
}
```

Here, `age` is a local variable of the function `greet()`.

It cannot be accessed directly from `main()`.

### 1. Local variable scope

Consider:

```cpp
#include <iostream>

int main()
{
    int x { 10 };

    {
        int y { 20 };

        std::cout << x + y << '\n';
    }

    std::cout << x << '\n';

    return 0;
}
```

- `x` belongs to the outer block.
- `y` belongs to the inner block.
- Both can be accessed inside the inner block.
- Only `x` can be accessed after the inner block ends.

### 2. Automatic storage duration

Local variables normally have automatic storage duration.

This means:
- They are created when execution reaches their definition.
- They are destroyed when their block ends.

Example:

```cpp
void example()
{
    int x { 10 };

    // x exists here.
}

// x is destroyed after the function ends.
```

You don't manually create or destroy ordinary local variables.

### 3. Function parameters are local variables too

```cpp
#include <iostream>

void display(int number)
{
    std::cout << number;
}
```

`number` is a function parameter.

It has local scope within `display()`.

---

## 7.4 Introduction to Global Variables

A global variable is declared outside all functions and namespaces.

Example:

```cpp
#include <iostream>

int score { 100 };

void display()
{
    std::cout << score << '\n';
}

int main()
{
    display();

    std::cout << score << '\n';

    return 0;
}
```

Output:

```text
100
100
```

Both functions can access the global variable.

### 1. Global variable scope

A global variable has global (file) scope.

It can be accessed from its point of declaration until the end of the relevant source file, subject to namespace and linkage rules.

### 2. Static storage duration

Global variables have static storage duration.

This means:
- They exist throughout the program's lifetime.
- They are initialized before `main()` begins, with some initialization-order details.
- They are destroyed when the program terminates.

### 3. Default initialization

Global variables are automatically zero-initialized if no initializer is provided.

```cpp
int score;
```

For a global variable, `score` starts with the value `0`.

Compare this with a local variable:

```cpp
void example()
{
    int score;

    // score has an indeterminate value.
}
```

This local variable has not been initialized. Reading it as an ordinary integer value is not safe.

**Best practice:** Initialize variables explicitly instead of relying on default initialization.

### 4. Dynamic initialization

Some global variables require runtime calculations to initialize.

```cpp
int getValue()
{
    return 100;
}

int score { getValue() };
```

This is an example of dynamic initialization.

Global initialization across multiple source files can introduce initialization-order problems.

Prefer simple initialization and avoid unnecessary global variables that depend on complicated runtime initialization.

---

## 7.5 Variable Shadowing (Name Hiding)

Variable shadowing happens when a variable declared in an inner scope has the same name as a variable in an outer scope.

The inner variable hides the outer variable within its scope.

Example:

```cpp
#include <iostream>

int main()
{
    int x { 10 };

    {
        int x { 20 };

        std::cout << x << '\n';
    }

    std::cout << x << '\n';

    return 0;
}
```

Output:

```text
20
10
```

Why?

- The outer `x` contains 10.
- The inner `x` contains 20.
- Inside the inner block, the inner variable hides the outer one.
- After the inner block ends, the outer variable becomes accessible again.

### Shadowing with global variables

```cpp
#include <iostream>

int value { 100 };

int main()
{
    int value { 50 };

    std::cout << value << '\n';
    std::cout << ::value << '\n';

    return 0;
}
```

Output:

```text
50
100
```

The local variable hides the global variable.

Use `::value` to explicitly access the global variable.

**Best practice:** Avoid shadowing because it can make code confusing and lead to bugs.

---

## 7.6 Internal Linkage

Before understanding internal linkage, you need to understand how C++ handles multiple source files.

### 1. What is a translation unit?

When C++ compiles a `.cpp` file, it first processes its preprocessor directives, including `#include`.

The resulting source file after preprocessing is called a **translation unit**.

For example:

```text
Project/
│
├── main.cpp
├── math.cpp
└── math.h
```

Each `.cpp` file is compiled into its own translation unit.

The linker later combines the compiled files into the final program.

### 2. What is linkage?

Linkage determines whether declarations with the same name in different scopes or translation units refer to the same entity.

There are three categories:

- No linkage
- Internal linkage
- External linkage

### 3. Internal linkage

An identifier with internal linkage can be used within one translation unit but cannot be accessed directly from another translation unit.

Use `static` for a non-constant global variable to give it internal linkage.

Example:

```cpp
// main.cpp

static int score { 100 };
```

The variable `score` is restricted to this translation unit.

Another file cannot access it through an external declaration.

### 4. Global const variables

Global `const` and `constexpr` variables have internal linkage by default.

Example:

```cpp
const int MAX_SCORE { 100 };
constexpr int MAX_LEVEL { 10 };
```

These variables are normally restricted to the translation unit in which they are defined.

This is useful when the same constant definition is placed in a header included by multiple source files.

### 5. Static functions

Functions can also have internal linkage.

```cpp
static void helper()
{
    // Only accessible within this translation unit.
}
```

This prevents other source files from directly accessing the function by name.

**Remember:** `static` at global scope controls linkage, not just variable lifetime.

---

## 7.7 External Linkage and Variable Forward Declarations

External linkage allows identifiers to be accessed across multiple translation units.

This is extremely important when building larger C++ projects.

### 1. Functions have external linkage by default

Suppose you have two files.

**math.cpp**

```cpp
#include <iostream>

void sayHi()
{
    std::cout << "Hello from math.cpp\n";
}
```

**main.cpp**

```cpp
void sayHi();

int main()
{
    sayHi();

    return 0;
}
```

Output:

```text
Hello from math.cpp
```

How does this work?

In `main.cpp`, we wrote:

```cpp
void sayHi();
```

This is called a **forward declaration**.

It tells the compiler that a function named `sayHi()` exists.

The linker later connects the function call to its actual definition in `math.cpp`.

### 2. Global variables with external linkage

Non-constant global variables have external linkage by default.

Example:

**data.cpp**

```cpp
int score { 100 };
```

**main.cpp**

```cpp
#include <iostream>

extern int score;

int main()
{
    std::cout << score;

    return 0;
}
```

Output:

```text
100
```

### 3. Understanding extern

The `extern` keyword is used to declare a variable that is defined elsewhere.

```cpp
extern int score;
```

This tells the compiler:

A variable named `score` exists somewhere else. Do not create another definition here.

The actual definition is:

```cpp
int score { 100 };
```

### 4. Declaration vs definition

A declaration tells the compiler about an identifier.

A definition actually creates the entity.

| Code | Meaning |
|---|---|
| `extern int x;` | Declaration |
| `int x { 10 };` | Definition |
| `void print();` | Function declaration |
| `void print() {}` | Function definition |

### 5. Important extern rules

For global variables:

```cpp
extern int x; // Forward declaration
int x { 10 }; // Definition
```

For a global constant:

```cpp
extern const int x; // Forward declaration
```

A `constexpr` variable cannot be forward-declared as `extern constexpr`.

**Best practice:** Prefer putting declarations in header files and definitions in source files when sharing non-inline global variables.

---

## 7.8 Why (Non-const) Global Variables Are Evil

Global variables are convenient, but using too many of them creates problems.

Consider:

```cpp
int score { 0 };

void increaseScore()
{
    score += 10;
}

void resetScore()
{
    score = 0;
}

void displayScore()
{
    std::cout << score;
}
```

Any function that can access `score` may change it.

This makes it difficult to understand where the value changed.

### Problems with global variables

**1. Difficult debugging**

If the value changes unexpectedly, you must find every location that modifies it.

**2. Hidden dependencies**

A function may depend on a global variable without showing that dependency in its parameters.

**3. Difficult testing**

Testing functions independently becomes harder when they rely on shared global state.

**4. Initialization problems**

Global variables that depend on other global variables can cause initialization-order issues.

### Better approach: Pass values through parameters

Instead of:

```cpp
int score { 100 };

void displayScore()
{
    std::cout << score;
}
```

Prefer:

```cpp
void displayScore(int score)
{
    std::cout << score;
}
```

Now the function clearly receives the value it needs.

### What about global constants?

Global constants are generally safer because they cannot be modified.

```cpp
constexpr double gravity { 9.81 };
```

This is much safer than a global variable that changes throughout the program.

**Best practice:** Prefer local variables, function parameters and return values. Use global variables only when there is a good reason.

---

## 7.9 Inline Functions and Variables

The `inline` keyword has an important role in C++.

It is often misunderstood as meaning that the compiler must replace a function call with the function's code.

That is not what it guarantees.

### 1. Inline functions

Example:

```cpp
inline int add(int a, int b)
{
    return a + b;
}
```

The compiler is allowed to replace a function call with its implementation if it considers that beneficial.

However, the `inline` keyword does not force this optimization.

### 2. Why is inline useful?

One important use is allowing the same inline function definition to appear in multiple translation units without causing a multiple-definition error, provided the definitions satisfy the One Definition Rule.

This makes inline functions useful in header files.

**math.h**

```cpp
#ifndef MATH_H
#define MATH_H

inline int add(int a, int b)
{
    return a + b;
}

#endif
```

Both `main.cpp` and another `.cpp` file can include this header.

### 3. Inline variables

C++17 introduced inline variables.

They allow a variable to be defined in a header and included by multiple translation units while still representing one shared entity.

Example:

```cpp
inline int score { 100 };
```

This is different from defining an ordinary global variable in a header.

An ordinary non-inline global definition included by multiple source files can cause a multiple-definition linker error.

### Important distinction

| Keyword | Main purpose |
|---|---|
| `inline` function | Allows suitable definitions in multiple translation units |
| `inline` variable | Allows a shared variable definition in multiple translation units |

**Remember:** `inline` is not simply a speed optimization. It also affects the One Definition Rule.

---

## 7.10 Sharing Global Constants Across Multiple Files (Using Inline Variables)

Imagine a project where multiple `.cpp` files need the same constant.

For example:

```cpp
constexpr double gravity { 9.81 };
```

You could define the constant separately in every file, but this creates duplication.

Instead, use an inline constant in a header.

### Example project structure

```text
Project/
│
├── main.cpp
├── physics.cpp
└── constants.h
```

### constants.h

```cpp
#ifndef CONSTANTS_H
#define CONSTANTS_H

inline constexpr double gravity { 9.81 };
inline constexpr double pi { 3.141592653589793 };

#endif
```

### physics.cpp

```cpp
#include "constants.h"

double calculateWeight(double mass)
{
    return mass * gravity;
}
```

### main.cpp

```cpp
#include <iostream>
#include "constants.h"

double calculateWeight(double mass);

int main()
{
    std::cout << calculateWeight(10.0) << '\n';

    std::cout << pi << '\n';

    return 0;
}
```

Output:

```text
98.1
3.14159
```

### Why use inline constexpr?

- `constexpr` means the value can be evaluated at compile time when used in a constant expression.
- `const` prevents modification.
- `inline` allows the same variable definition to appear in multiple translation units.

This is a common modern C++ approach for shared global constants.

---

## 7.11 Static Local Variables

Normally, local variables are destroyed when their function ends.

But what if you want a local variable to remember its previous value between function calls?

This is where `static` local variables are useful.

### 1. Normal local variable

```cpp
#include <iostream>

void counter()
{
    int count { 0 };

    ++count;

    std::cout << count << '\n';
}

int main()
{
    counter();
    counter();
    counter();

    return 0;
}
```

Output:

```text
1
1
1
```

Why?

Every time `counter()` runs:
1. `count` is created.
2. It starts at 0.
3. It is incremented to 1.
4. The function ends.
5. `count` is destroyed.

### 2. Static local variable

Now add `static`.

```cpp
#include <iostream>

void counter()
{
    static int count { 0 };

    ++count;

    std::cout << count << '\n';
}

int main()
{
    counter();
    counter();
    counter();

    return 0;
}
```

Output:

```text
1
2
3
```

Why?

A static local variable:
- Is initialized only once.
- Retains its value between function calls.
- Exists for the entire program lifetime.
- Can only be accessed within its declared scope.

### 3. Real-world example

Imagine tracking how many times a function is called.

```cpp
#include <iostream>

void display()
{
    static int calls { 0 };

    ++calls;

    std::cout << "Function called: " << calls << " times\n";
}

int main()
{
    display();
    display();
    display();

    return 0;
}
```

Output:

```text
Function called: 1 times
Function called: 2 times
Function called: 3 times
```

### 4. Important distinction

A static local variable has:

- Block scope.
- Static storage duration.
- No linkage.

It can survive outside the function's execution, but it cannot be accessed outside its declared scope.

Since C++11, initialization of function-local static variables is guaranteed to be thread-safe.

---

## 7.12 Scope, Duration, and Linkage Summary

This is one of the most important sections of the chapter.

There are three separate concepts:

1. Scope
2. Duration
3. Linkage

Do not confuse them.

### 1. Scope

Scope determines **where an identifier can be accessed** in the source code.

Examples:
- Block scope
- Global (file) scope
- Namespace scope

### 2. Duration

Duration determines **how long an object exists in memory**.

Important types:

| Duration | Meaning |
|---|---|
| Automatic | Created and destroyed according to block execution |
| Static | Exists for the entire program |
| Dynamic | Exists until explicitly released |

Examples:

```cpp
void example()
{
    int x { 10 };        // Automatic duration
    static int y { 20 }; // Static duration
    int* z { new int };  // Dynamic duration for the allocated int

    delete z;
}
```

The pointer `z` itself has automatic duration. The integer allocated using `new` has dynamic duration.

### 3. Linkage

Linkage determines whether declarations in different scopes or translation units refer to the same entity.

| Linkage | Meaning |
|---|---|
| No linkage | Identifier refers to its own entity |
| Internal linkage | Shared only within one translation unit |
| External linkage | Can refer to the same entity across translation units |

### Complete comparison table

| Variable | Scope | Duration | Linkage |
|---|---|---|---|
| Local variable | Block | Automatic | None |
| Static local | Block | Static | None |
| Global non-const | Global/file | Static | External |
| Global `static` variable | Global/file | Static | Internal |
| Global `const` variable | Global/file | Static | Internal by default |
| Global `constexpr` variable | Global/file | Static | Internal by default |
| Inline global variable | Global/file | Static | External |
| Function parameter | Block | Automatic | None |

### The easiest way to remember

- Scope = Where can I access it?
- Duration = How long does it exist?
- Linkage = Can another translation unit refer to the same entity?

These are three different questions.

---

## 7.13 Using Declarations and Using Directives

You have probably written:

```cpp
std::cout << "Hello";
std::string name;
```

The `std::` prefix tells C++ to look inside the `std` namespace.

C++ provides two ways to avoid writing the namespace prefix repeatedly.

### 1. Using declaration

A using declaration brings one specific name into the current scope.

```cpp
#include <iostream>

using std::cout;

int main()
{
    cout << "Hello\n";

    return 0;
}
```

Now you can use `cout` without writing `std::`.

Only the name `cout` is brought into the current scope.

### 2. Using directive

A using directive makes names from a namespace available for unqualified lookup in the relevant scope.

```cpp
#include <iostream>

using namespace std;

int main()
{
    cout << "Hello\n";

    return 0;
}
```

Now you can use `cout` without `std::`.

### Difference

| Using declaration | Using directive |
|---|---|
| Imports one specific name | Makes namespace names available for lookup |
| More controlled | Can introduce naming conflicts |
| Example: `using std::cout;` | Example: `using namespace std;` |

### Why avoid using namespace std in headers?

Imagine a header containing:

```cpp
using namespace std;
```

Every source file that includes that header may be affected by the directive.

This can create naming conflicts and make code harder to maintain.

**Best practice:**
- Prefer `std::cout` and `std::string`.
- Use specific using declarations when appropriate.
- Avoid `using namespace std;` in header files.
- Avoid global using directives in large projects.

---

## 7.14 Unnamed and Inline Namespaces

This lesson introduces two namespace variations.

### 1. Unnamed namespaces

An unnamed namespace is a namespace without a name.

Example:

```cpp
#include <iostream>

namespace
{
    int score { 100 };

    void display()
    {
        std::cout << score << '\n';
    }
}

int main()
{
    display();

    return 0;
}
```

Anything declared inside an unnamed namespace has internal linkage.

This means it is restricted to the current translation unit.

Unnamed namespaces are useful for keeping implementation details private within a `.cpp` file.

### 2. Inline namespaces

An inline namespace allows its members to be accessed as if they were directly inside the enclosing namespace.

Example:

```cpp
#include <iostream>

namespace MyLibrary
{
    inline namespace Version2
    {
        void display()
        {
            std::cout << "Version 2\n";
        }
    }
}

int main()
{
    MyLibrary::display();

    return 0;
}
```

Notice that we did not need to write:

```cpp
MyLibrary::Version2::display();
```

Because `Version2` is an inline namespace, its members can be accessed directly through `MyLibrary`.

### Why are inline namespaces useful?

They can help library developers manage different API versions.

For example:

```cpp
namespace Library
{
    namespace Version1
    {
        void print();
    }

    inline namespace Version2
    {
        void print();
    }
}
```

Unqualified access to `Library::print()` uses the inline namespace version.

**Remember:**
- Unnamed namespace = private implementation details within one translation unit.
- Inline namespace = allows members to be accessed through the enclosing namespace.

---

