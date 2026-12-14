# Chapter 11: Function Overloading and Function Templates

---

## 11.1 Introduction to Function Overloading

Imagine you want to create a function that adds two numbers.

You write:

```cpp
int add(int a, int b)
{
    return a + b;
}
```

This works for integers.

But what if you want to add two `double` values?

One approach is to create another function with a different name:

```cpp
int addInteger(int a, int b)
{
    return a + b;
}

double addDouble(double a, double b)
{
    return a + b;
}
```

This works, but managing multiple names for the same operation becomes inconvenient.

C++ provides a better solution: **function overloading**.

### What is function overloading?

Function overloading allows us to create multiple functions with the same name, provided their parameter lists are different.

Example:

```cpp
#include <iostream>

int add(int a, int b)
{
    return a + b;
}

double add(double a, double b)
{
    return a + b;
}

int main()
{
    std::cout << add(10, 20) << '\n';
    std::cout << add(2.5, 3.5) << '\n';

    return 0;
}
```

Output:

```text
30
6
```

What happened?

- `add(10, 20)` calls the integer version.
- `add(2.5, 3.5)` calls the double version.

The compiler determines which function to call based on the arguments.

### Another example: Different number of parameters

```cpp
#include <iostream>

int add(int a, int b)
{
    return a + b;
}

int add(int a, int b, int c)
{
    return a + b + c;
}

int main()
{
    std::cout << add(10, 20) << '\n';
    std::cout << add(10, 20, 30) << '\n';
}
```

Output:

```text
30
60
```

Both functions have the same name, but different numbers of parameters.

### Why is overloading useful?

Imagine Shadow Realms has different ways of calculating damage:

```cpp
int calculateDamage(int attack, int defense);

double calculateDamage(double attack, double defense);

int calculateDamage(int attack, int defense, int bonus);
```

Instead of remembering three different function names, you only need to remember `calculateDamage()`.

**Remember:** Function overloading makes related operations easier to organize and use.

---

## 11.2 Function Overload Differentiation

How does C++ determine whether two functions are actually different?

An overloaded function can be differentiated using:

1. Number of parameters.
2. Types of parameters.
3. Certain additional distinctions for member functions, which we'll study later.

### 1. Different number of parameters

```cpp
int calculate(int a, int b)
{
    return a + b;
}

int calculate(int a, int b, int c)
{
    return a + b + c;
}
```

These are valid overloads.

### 2. Different parameter types

```cpp
int calculate(int a, int b)
{
    return a + b;
}

double calculate(double a, double b)
{
    return a + b;
}
```

These are also valid overloads.

### 3. Different parameter order

```cpp
void display(int a, double b)
{
    // ...
}

void display(double a, int b)
{
    // ...
}
```

These functions are different because their parameter types appear in a different order.

### What cannot differentiate overloaded functions?

**1. Different return types alone**

This is invalid:

```cpp
int getValue()
{
    return 10;
}

double getValue()
{
    return 10.5;
}
```

Why?

Both functions have:

- Same name.
- Same number of parameters.
- Same parameter types.

The compiler cannot use the return type to distinguish them.

**2. Different parameter names**

This is also invalid:

```cpp
int add(int a, int b)
{
    return a + b;
}

int add(int x, int y)
{
    return x + y;
}
```

Parameter names do not matter when differentiating overloads.

**3. Different const qualifiers on value parameters**

This is invalid:

```cpp
void display(int value)
{
}

void display(const int value)
{
}
```

For parameters passed by value, top-level `const` does not create a different overload.

### Summary

| Difference | Valid overload? |
|---|---|
| Different parameter count | Yes |
| Different parameter types | Yes |
| Different parameter order | Yes |
| Different return type only | No |
| Different parameter names | No |
| Top-level const on value parameter | No |

---

## 11.3 Function Overload Resolution and Ambiguous Matches

When you call an overloaded function, C++ must decide which version to execute.

This process is called **overload resolution**.

Example:

```cpp
#include <iostream>

void print(int value)
{
    std::cout << "Integer: " << value << '\n';
}

void print(double value)
{
    std::cout << "Double: " << value << '\n';
}

int main()
{
    print(10);
    print(5.5);
}
```

Output:

```text
Integer: 10
Double: 5.5
```

The compiler finds the best match for each argument.

### How does the compiler choose?

A simplified order of preference:

1. Exact match.
2. Numeric promotion.
3. Numeric conversion.
4. Other viable standard conversions and user-defined conversions, according to the overload ranking rules.

An exact match is preferred over a promotion, and a promotion is preferred over a numeric conversion.

### Example 1: Exact match

```cpp
void display(int value)
{
    std::cout << "Integer\n";
}

void display(double value)
{
    std::cout << "Double\n";
}

int main()
{
    display(10);
}
```

The argument is an `int`.

The compiler chooses `display(int)` because it is an exact match.

### Example 2: Numeric promotion

```cpp
#include <iostream>

void display(int value)
{
    std::cout << "Integer\n";
}

void display(double value)
{
    std::cout << "Double\n";
}

int main()
{
    char letter{'A'};

    display(letter);
}
```

A `char` is promoted to `int`.

The compiler chooses `display(int)` rather than converting the `char` to `double`.

### Example 3: Numeric conversion

```cpp
void display(int value)
{
    std::cout << "Integer\n";
}

void display(double value)
{
    std::cout << "Double\n";
}

int main()
{
    display(5.5f);
}
```

The argument is a `float`.

It can be promoted to `double`, so `display(double)` is selected.

### What is an ambiguous match?

Sometimes the compiler finds multiple equally good matches.

Example:

```cpp
void display(int a, double b)
{
}

void display(double a, int b)
{
}

int main()
{
    display(10, 10);
}
```

What happens?

The arguments are:

```text
10 -> int
10 -> int
```

Possible matches:

- First function: first argument is exact, second requires conversion.
- Second function: first argument requires conversion, second is exact.

Neither overload is better overall.

The compiler cannot decide.

This is called an **ambiguous match**, and the program fails to compile.

### How to fix ambiguity

You can explicitly cast the arguments:

```cpp
int main()
{
    display(10, static_cast<double>(10));
}
```

Now the first overload is an exact match.

### Another ambiguous example

```cpp
void print(long value)
{
}

void print(double value)
{
}

int main()
{
    print(10);
}
```

An `int` can be converted to either `long` or `double`.

Neither conversion is preferred in this case, so the call is ambiguous.

**Remember:** If the compiler cannot determine the best overload, you must make the call more specific.

---

## 11.4 Deleting Functions

Sometimes we want to prevent a function from being called with a particular type.

C++ provides the `= delete` syntax.

Example:

```cpp
void print(int value)
{
    std::cout << value << '\n';
}

void print(double value) = delete;
```

Now:

```cpp
int main()
{
    print(10);   // Works
    print(5.5);  // Compilation error
}
```

We explicitly deleted the `double` version.

### Why delete a function?

Imagine you have a function that accepts an integer player ID.

You don't want someone accidentally passing a floating-point ID.

```cpp
void loadPlayer(int playerID)
{
    // Load player.
}

void loadPlayer(double playerID) = delete;
```

Now:

```cpp
loadPlayer(100);   // Valid
loadPlayer(100.5); // Compilation error
```

This prevents accidental misuse.

### Deleting functions to prevent implicit conversions

Consider:

```cpp
void print(int value)
{
    std::cout << value << '\n';
}

void print(double value) = delete;
```

Passing a `double` directly selects the deleted overload, producing a compilation error instead of silently converting it to an integer.

**Remember:** `= delete` tells the compiler that a particular function must not be used.

---

## 11.5 Default Arguments

A default argument is a value automatically used when the caller does not provide an argument.

Example:

```cpp
#include <iostream>

void greet(std::string name, int level = 1)
{
    std::cout << "Welcome " << name
              << "! Level: " << level << '\n';
}

int main()
{
    greet("Hero");
    greet("Warrior", 5);
}
```

Output:

```text
Welcome Hero! Level: 1
Welcome Warrior! Level: 5
```

In the first call, we did not provide `level`.

C++ automatically used the default value `1`.

### Rules for default arguments

Default arguments must be assigned to the rightmost parameters.

Valid:

```cpp
void display(int a, int b = 10, int c = 20);
```

Invalid:

```cpp
void display(int a = 10, int b, int c = 20);
```

Why?

Because if an argument is missing, C++ fills in default arguments from the right side.

### Another example

```cpp
void attack(int damage, int bonus = 0, int multiplier = 1)
{
    int totalDamage{(damage + bonus) * multiplier};

    std::cout << totalDamage << '\n';
}
```

Calls:

```cpp
attack(10);
attack(10, 5);
attack(10, 5, 2);
```

Results:

```text
10
15
30
```

### Default arguments and function overloading

Default arguments are not used to differentiate overloaded functions.

For example:

```cpp
void display(int value)
{
}

void display(int value, int extra = 0)
{
}
```

This is allowed as a declaration of two different overloads, but a call such as:

```cpp
display(10);
```

is ambiguous because both overloads can accept one argument.

### Important

Default arguments provide optional parameters. They do not create additional functions.

---

## 11.6 Function Templates

Function overloading is useful, but it can still create repeated code.

Consider:

```cpp
int getMaximum(int a, int b)
{
    return (a > b) ? a : b;
}

double getMaximum(double a, double b)
{
    return (a > b) ? a : b;
}
```

Both functions do exactly the same thing.

The only difference is their data type.

What if we want to support:

- `int`
- `double`
- `float`
- `long`
- Other compatible types

Writing a separate function for every type would be repetitive.

This is where **function templates** come in.

### What is a function template?

A function template is a blueprint for creating functions that work with different data types.

Example:

```cpp
#include <iostream>

template <typename T>
T getMaximum(T a, T b)
{
    return (a > b) ? a : b;
}

int main()
{
    std::cout << getMaximum(10, 20) << '\n';

    std::cout << getMaximum(5.5, 2.5) << '\n';
}
```

Output:

```text
20
5.5
```

Let's understand the syntax.

```cpp
template <typename T>
```

This tells the compiler that we are defining a template.

`T` is a placeholder for a type.

```cpp
T getMaximum(T a, T b)
```

Here:

- Return type is `T`.
- First parameter is `T`.
- Second parameter is `T`.

When we call the function, the compiler determines what `T` should represent.

### What is typename?

`typename` introduces a type template parameter.

You can also write:

```cpp
template <class T>
```

For a type template parameter, `class` and `typename` mean the same thing here.

### Another example: Printing values

```cpp
#include <iostream>

template <typename T>
void printValue(T value)
{
    std::cout << value << '\n';
}

int main()
{
    printValue(10);
    printValue(5.5);
    printValue('A');
}
```

The same function template works with different types.

### Why are templates useful?

Without templates:

```cpp
int add(int a, int b);

double add(double a, double b);

float add(float a, float b);
```

With templates:

```cpp
template <typename T>
T add(T a, T b)
{
    return a + b;
}
```

One definition can serve multiple types.

**Remember:** Templates are the foundation of generic programming in C++.

---

## 11.7 Function Template Instantiation

A function template is a blueprint. It is not itself an ordinary function for one specific type.

When we use it with a particular type, the compiler creates a function for that type.

This process is called **template instantiation**.

Example:

```cpp
template <typename T>
T add(T a, T b)
{
    return a + b;
}

int main()
{
    add(10, 20);

    add(2.5, 3.5);
}
```

What happens?

### First call

```cpp
add(10, 20);
```

Both arguments are integers.

The compiler instantiates a function equivalent to:

```cpp
int add(int a, int b)
{
    return a + b;
}
```

### Second call

```cpp
add(2.5, 3.5);
```

Both arguments are doubles.

The compiler instantiates a function equivalent to:

```cpp
double add(double a, double b)
{
    return a + b;
}
```

These are called **function instances**.

### Implicit instantiation

When the compiler creates an instance because it encounters a function-template call, this is called implicit instantiation.

Example:

```cpp
add(10, 20);
```

The compiler deduces the type and creates the required instance.

### Explicit template arguments

You can also tell the compiler which type to use.

```cpp
add<int>(10, 20);
```

Here, we explicitly specify `T` as `int`.

Another example:

```cpp
add<double>(10, 20);
```

Both integer arguments are converted to `double` for the function call.

### Important difference

```cpp
add(10, 20);
```

The compiler deduces the template type from the arguments.

```cpp
add<double>(10, 20);
```

We explicitly specify the template type.

**Remember:** Template instantiation creates a concrete function from a function-template blueprint.

---

## 11.8 Function Templates with Multiple Template Types

So far, we have used only one template type.

But what if we want a function that accepts two different types?

Example:

```cpp
template <typename T>
T add(T a, T b)
{
    return a + b;
}
```

This function expects both arguments to have the same deduced type.

What if we call:

```cpp
add(10, 5.5);
```

The compiler tries to deduce `T` from both arguments:

- First argument suggests `int`.
- Second argument suggests `double`.

There is no single deduced `T`, so template argument deduction fails.

### Solution: Use multiple template types

```cpp
#include <iostream>

template <typename T1, typename T2>
auto add(T1 a, T2 b)
{
    return a + b;
}

int main()
{
    std::cout << add(10, 5.5) << '\n';
}
```

Output:

```text
15.5
```

Let's understand:

```cpp
template <typename T1, typename T2>
```

We have two template type parameters.

```cpp
auto add(T1 a, T2 b)
```

- First argument uses `T1`.
- Second argument uses `T2`.
- `auto` allows the compiler to deduce the return type.

### Another example

```cpp
template <typename T1, typename T2>
void display(T1 a, T2 b)
{
    std::cout << a << " " << b << '\n';
}
```

Calls:

```cpp
display(10, 5.5);
display('A', 100);
display(2.5f, 10);
```

The function can accept different combinations of types.

### Important

Template argument deduction does not automatically convert arguments to make conflicting deductions agree.

For example:

```cpp
template <typename T>
T add(T a, T b)
{
    return a + b;
}

int main()
{
    add(10, 5.5); // Error
}
```

Even though an ordinary overloaded function might allow conversions, this template call cannot deduce one `T` from conflicting argument types.

You can solve it by using two template parameters or by explicitly specifying a common type.

---

## 11.9 Non-type Template Parameters

Until now, our template parameters represented types.

Example:

```cpp
template <typename T>
```

But template parameters can also represent compile-time values.

These are called **non-type template parameters**.

Example:

```cpp
template <int size>
void printNumber()
{
    std::cout << size << '\n';
}
```

Here, `size` is not a type.

It is an integer value supplied when the template is used.

### Calling the function

```cpp
int main()
{
    printNumber<10>();
    printNumber<50>();
}
```

Output:

```text
10
50
```

The compiler creates different instances for the different values.

### Another example: Fixed-size arrays

```cpp
#include <iostream>

template <int size>
void printArray(int (&array)[size])
{
    for (int i = 0; i < size; ++i)
    {
        std::cout << array[i] << ' ';
    }

    std::cout << '\n';
}

int main()
{
    int numbers[3]{10, 20, 30};

    printArray(numbers);
}
```

The compiler deduces the array size as `3`.

### Using constexpr values

Non-type template arguments must satisfy compile-time requirements.

Example:

```cpp
constexpr int MAX_LEVEL{10};

template <int level>
void displayLevel()
{
    std::cout << "Level: " << level << '\n';
}

int main()
{
    displayLevel<MAX_LEVEL>();
}
```

This works because `MAX_LEVEL` is a compile-time constant.

### Using auto for non-type template parameters

Modern C++ also allows:

```cpp
template <auto value>
void display()
{
    std::cout << value << '\n';
}
```

Now the compiler deduces the type of the non-type template argument.

Example:

```cpp
display<10>();
display<5.5>();
display<'A'>();
```

### Why are non-type template parameters useful?

They are useful when a template needs a value known at compile time.

Examples include:

- Fixed-size arrays.
- Compile-time configuration.
- Buffer sizes.
- Compile-time constants.

---

## 11.10 Using Function Templates in Multiple Files

As programs become larger, we usually split our code into multiple files.

For normal functions, we often put declarations in header files and definitions in source files.

Example:

**Math.h**

```cpp
#ifndef MATH_H
#define MATH_H

int add(int a, int b);

#endif
```

**Math.cpp**

```cpp
#include "Math.h"

int add(int a, int b)
{
    return a + b;
}
```

**main.cpp**

```cpp
#include <iostream>
#include "Math.h"

int main()
{
    std::cout << add(10, 20) << '\n';
}
```

This works because the function definition is compiled into an object file, and the linker can find it.

### Why are templates different?

Consider:

**Math.h**

```cpp
#ifndef MATH_H
#define MATH_H

template <typename T>
T add(T a, T b);

#endif
```

**Math.cpp**

```cpp
#include "Math.h"

template <typename T>
T add(T a, T b)
{
    return a + b;
}
```

**main.cpp**

```cpp
#include <iostream>
#include "Math.h"

int main()
{
    std::cout << add(10, 20) << '\n';
}
```

This commonly results in a linker error.

Why?

The compiler compiling `main.cpp` can see the template declaration, but it cannot see the template definition.

It needs the definition to instantiate the required function.

### Recommended solution: Put the definition in the header

**Math.h**

```cpp
#ifndef MATH_H
#define MATH_H

template <typename T>
T add(T a, T b)
{
    return a + b;
}

#endif
```

**main.cpp**

```cpp
#include <iostream>
#include "Math.h"

int main()
{
    std::cout << add(10, 20) << '\n';
    std::cout << add(2.5, 3.5) << '\n';
}
```

Now the compiler can see the template definition wherever it is used.

### What about explicit instantiation?

It is possible to keep template definitions in a source file by explicitly instantiating the specific types that will be needed.

For example:

**Math.h**

```cpp
#ifndef MATH_H
#define MATH_H

template <typename T>
T add(T a, T b);

#endif
```

**Math.cpp**

```cpp
#include "Math.h"

template <typename T>
T add(T a, T b)
{
    return a + b;
}

template int add<int>(int, int);
template double add<double>(double, double);
```

The explicit instantiation definitions tell the compiler to generate those specific function instances.

This approach is useful in some larger projects, but putting template definitions in headers is the simplest and most common approach when learning templates.

**Remember:** The compiler generally needs to see a template definition where it is instantiated.

---

