# Chapter 16 — Dynamic Arrays: `std::vector`

---

## 16.1 — Introduction to Containers and Arrays

### What is a container?

A **container** is an object that stores a collection of other objects.

For example, imagine a game where you need to store:

- Player health
- Player gold
- Player inventory
- Enemy health
- Player scores

Instead of creating separate variables for every item, we can store related values together.

A container stores multiple elements and provides ways to access and manipulate them.

### What is an array?

An **array** stores a sequence of elements of the same type.

Example:

```cpp
int scores[]{ 90, 85, 78, 95, 88 };
```

Conceptually:

| Index | Value |
|---|---:|
| 0 | 90 |
| 1 | 85 |
| 2 | 78 |
| 3 | 95 |
| 4 | 88 |

Important properties:

- All elements have the same type.
- Elements are stored contiguously in memory for ordinary arrays.
- Each element can be accessed using an index.
- Indexing starts from `0`.

### Three common array types in C++

1. C-style arrays
2. `std::array`
3. `std::vector`

For now, our focus is `std::vector`.

### What is `std::vector`?

`std::vector` is a dynamic array provided by the C++ Standard Library.

A dynamic array can change its size while the program is running.

For example:

```cpp
#include <vector>

int main()
{
    std::vector<int> numbers{ 10, 20, 30 };
}
```

Here:

- `std::vector` is the container type.
- `int` is the element type.
- `numbers` is the vector object.
- The vector contains three integers.

Think of a vector as an array that can grow and shrink.

---

## 16.2 — Introduction to `std::vector` and List Constructors

### Including the vector header

To use vectors, include:

```cpp
#include <vector>
```

### Creating vectors

```cpp
#include <vector>

int main()
{
    std::vector<int> empty{};

    std::vector<int> numbers{ 10, 20, 30, 40 };

    std::vector<int> scores(5);
}
```

The three vectors are different:

| Declaration | Result |
|---|---|
| `std::vector<int> empty{}` | Empty vector |
| `std::vector<int> numbers{10, 20, 30, 40}` | Four elements |
| `std::vector<int> scores(5)` | Five value-initialized integers |

For `scores`, the five integers are initialized to `0`.

### Important: Braces vs parentheses

This is one of the most important vector concepts.

```cpp
std::vector<int> a{ 5 };
std::vector<int> b(5);
```

These are NOT equivalent.

**Vector `a`:**

```text
[5]
```

One element containing the value `5`.

**Vector `b`:**

```text
[0, 0, 0, 0, 0]
```

Five elements initialized to zero.

Another example:

```cpp
std::vector<int> numbers(5, 10);
```

This creates five elements, each initialized to `10`.

```text
[10, 10, 10, 10, 10]
```

### List initialization

We can initialize a vector with multiple values:

```cpp
std::vector<int> numbers{ 2, 4, 6, 8, 10 };
```

This uses the vector's initializer-list constructor.

### Class Template Argument Deduction (CTAD)

Since C++17, the compiler can often determine the vector element type automatically.

Instead of:

```cpp
std::vector<int> numbers{ 10, 20, 30 };
```

We can write:

```cpp
std::vector numbers{ 10, 20, 30 };
```

The compiler deduces that the vector contains integers.

Another example:

```cpp
std::vector names{ "Alex", "John", "Sam" };
```

The compiler deduces an appropriate element type from the initializers. If you specifically need `std::string`, use an explicit type and include `<string>`.

### Accessing vector elements

We use the subscript operator `[]`.

```cpp
std::vector<int> numbers{ 10, 20, 30, 40 };

std::cout << numbers[0] << '\n';
std::cout << numbers[2] << '\n';
```

Output:

```text
10
30
```

Remember: indexing begins at zero.

### Useful vector functions

```cpp
numbers.size();   // Number of elements
numbers.empty();  // Returns true if empty
numbers.at(0);    // Access element with bounds checking
```

Example:

```cpp
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> numbers{ 10, 20, 30 };

    std::cout << numbers.size() << '\n';
    std::cout << numbers.empty() << '\n';
}
```

Output:

```text
3
0
```

The second output is `0` because the vector is not empty. A `bool` is printed as `0` or `1` by default.

---

## 16.3 — `std::vector` and the Unsigned Length and Subscript Problem

### Understanding `.size()`

When we call:

```cpp
numbers.size();
```

The function returns an unsigned integer type.

More specifically, standard containers expose a nested type called `size_type`, which is generally an alias for `std::size_t`.

Example:

```cpp
std::vector<int> numbers{ 10, 20, 30 };

std::size_t length{ numbers.size() };
```

To use `std::size_t` directly, include:

```cpp
#include <cstddef>
```

### What is the problem with unsigned integers?

Unsigned integers cannot represent negative values.

```cpp
unsigned int x{ 5 };
```

If we subtract a larger number:

```cpp
x = x - 10;
```

The result wraps around to a very large unsigned value.

This can cause unexpected behavior.

### The signed/unsigned comparison problem

Consider:

```cpp
int i{ -1 };

std::vector<int> numbers{ 10, 20, 30 };

if (i < numbers.size())
{
    // ...
}
```

Here:

- `i` is signed.
- `numbers.size()` returns an unsigned type.

When the comparison occurs, the signed value may be converted to an unsigned value. A negative number can therefore become a very large positive number.

This can produce unexpected comparison results.

### Recommended solution: use `std::size_t`

```cpp
#include <cstddef>
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> numbers{ 10, 20, 30 };

    for (std::size_t i{ 0 }; i < numbers.size(); ++i)
    {
        std::cout << numbers[i] << '\n';
    }
}
```

This avoids the signed/unsigned mismatch.

### Using `.at()` instead of `[]`

There are two common ways to access vector elements.

```cpp
numbers[2];
numbers.at(2);
```

The difference:

| Method | Behavior |
|---|---|
| `[]` | No runtime bounds checking |
| `.at()` | Checks whether the index is valid |

Example:

```cpp
std::vector<int> numbers{ 10, 20, 30 };

std::cout << numbers[10];     // Invalid index: undefined behavior
std::cout << numbers.at(10);  // Throws std::out_of_range
```

An uncaught exception from `.at()` will normally terminate the program.

**Rule:** Use `[]` when you know the index is valid. Use `.at()` when runtime bounds checking is useful.

### C++20: `std::ssize()`

C++20 introduced `std::ssize()`, which returns a signed length.

```cpp
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> numbers{ 10, 20, 30 };

    auto length{ std::ssize(numbers) };

    std::cout << length;
}
```

Include `<iterator>` for `std::ssize`.

This can be useful when working with signed indices.

---

## 16.4 — Passing `std::vector` to Functions

A vector is an object, so we can pass it to functions just like other objects.

However, we need to think about copying.

### Pass by value

```cpp
void printNumbers(std::vector<int> numbers)
{
    for (int number : numbers)
    {
        std::cout << number << '\n';
    }
}
```

Calling this function creates a copy of the vector.

For large vectors, this can be expensive.

### Pass by const reference

If we only need to read the vector, use a const reference.

```cpp
void printNumbers(const std::vector<int>& numbers)
{
    for (int number : numbers)
    {
        std::cout << number << '\n';
    }
}
```

Advantages:

- No vector copy.
- Original vector cannot be modified through this reference.
- Efficient for large vectors.

### Pass by non-const reference

If the function needs to modify the original vector:

```cpp
void addNumber(std::vector<int>& numbers)
{
    numbers.push_back(100);
}
```

Example:

```cpp
int main()
{
    std::vector<int> numbers{ 10, 20, 30 };

    addNumber(numbers);

    // numbers now contains 10, 20, 30, 100
}
```

### Summary

| Parameter | Purpose |
|---|---|
| `std::vector<int> v` | Makes a copy |
| `const std::vector<int>& v` | Reads without copying |
| `std::vector<int>& v` | Modifies the original |

**Rule:** Prefer `const std::vector<T>&` when a function only needs to read a vector.

---

## 16.5 — Returning `std::vector` and Introduction to Move Semantics

### Returning a vector

A function can create and return a vector.

```cpp
#include <vector>

std::vector<int> createNumbers()
{
    std::vector<int> numbers{ 10, 20, 30, 40 };

    return numbers;
}
```

Usage:

```cpp
int main()
{
    std::vector<int> values{ createNumbers() };
}
```

### Why is returning by value okay?

You might remember that passing a large object by value creates a copy.

However, returning a vector by value is generally efficient.

C++ can use:

1. **Return Value Optimization (RVO):** The returned object can be constructed directly in the destination.
2. **Move semantics:** Resources can be transferred instead of copying all elements.

Therefore, you should generally return vectors by value when the function creates a new vector.

### Never return a reference to a local vector

Incorrect:

```cpp
std::vector<int>& createNumbers()
{
    std::vector<int> numbers{ 10, 20, 30 };

    return numbers;
}
```

Why is this wrong?

- `numbers` is a local variable.
- It is destroyed when the function ends.
- Returning a reference to it creates a dangling reference.

Correct:

```cpp
std::vector<int> createNumbers()
{
    std::vector<int> numbers{ 10, 20, 30 };

    return numbers;
}
```

### What is move semantics?

Normally, copying an object means creating another object with equivalent contents.

Moving allows an object to transfer resources to another object.

A vector typically manages dynamically allocated memory. Moving a vector can transfer ownership of that allocation rather than copying every element.

Conceptually:

```text
Before moving:

Vector A ---> [10, 20, 30, 40]

After moving:

Vector A ---> moved-from state
Vector B ---> [10, 20, 30, 40]
```

A moved-from object remains valid, but its exact value is generally unspecified. You should not assume it is empty.

### Understanding `std::move`

`std::move` is defined in `<utility>`.

```cpp
#include <utility>
#include <vector>

int main()
{
    std::vector<int> first{ 10, 20, 30 };

    std::vector<int> second{ std::move(first) };
}
```

Important:

**`std::move` does not move anything by itself.**

It converts its argument into an expression that can be treated as an rvalue, allowing a move operation to be selected.

The actual move happens when an appropriate move constructor or move assignment operator is called.

For now, remember:

- Copying duplicates values/resources.
- Moving can transfer resources.
- Returning a vector by value is normally efficient.
- Do not use `std::move` unnecessarily on a local variable in a return statement; it can prevent useful copy elision.

---

## 16.6 — Arrays and Loops

We often need to access every element in a vector.

This process is called **traversal** or **iteration**.

### Using a regular for loop

```cpp
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> numbers{ 10, 20, 30, 40, 50 };

    for (std::size_t i{ 0 }; i < numbers.size(); ++i)
    {
        std::cout << numbers[i] << '\n';
    }
}
```

Output:

```text
10
20
30
40
50
```

Let's understand the loop:

```cpp
std::size_t i{ 0 };
```

Starts the index at zero.

```cpp
i < numbers.size();
```

Keeps the loop running while the index is smaller than the vector length.

```cpp
++i
```

Moves to the next index.

### Understanding off-by-one errors

Suppose a vector has five elements.

Its valid indices are:

```text
0, 1, 2, 3, 4
```

This is correct:

```cpp
for (std::size_t i{ 0 }; i < numbers.size(); ++i)
```

This is incorrect:

```cpp
for (std::size_t i{ 0 }; i <= numbers.size(); ++i)
```

The incorrect loop attempts to access index `5`, which is outside the vector.

**Remember:** Use `<`, not `<=`, when traversing a vector by index.

---

## 16.7 — Arrays, Loops, and Sign Challenge Solutions

This lesson reinforces vector traversal and indexing.

A common task is to calculate something using every element in a vector.

### Example: Calculate the sum

```cpp
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> numbers{ 10, 20, 30, 40 };

    int sum{ 0 };

    for (std::size_t i{ 0 }; i < numbers.size(); ++i)
    {
        sum += numbers[i];
    }

    std::cout << "Sum: " << sum << '\n';
}
```

Output:

```text
Sum: 100
```

### Example: Find the largest number

```cpp
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> numbers{ 10, 45, 20, 80, 30 };

    int largest{ numbers[0] };

    for (std::size_t i{ 1 }; i < numbers.size(); ++i)
    {
        if (numbers[i] > largest)
        {
            largest = numbers[i];
        }
    }

    std::cout << "Largest: " << largest << '\n';
}
```

Output:

```text
Largest: 80
```

Notice that we start at index `1` because we already used the first element as our initial largest value.

**Important:** This example assumes the vector is not empty. Always check before accessing `numbers[0]` if the vector could be empty.

---

## 16.8 — Range-Based For Loops (For-Each)

C++ provides a simpler way to traverse containers.

It is called the **range-based for loop** or **for-each loop**.

Instead of manually managing an index, we directly access each element.

### Regular for loop

```cpp
for (std::size_t i{ 0 }; i < numbers.size(); ++i)
{
    std::cout << numbers[i] << '\n';
}
```

### Range-based for loop

```cpp
for (int number : numbers)
{
    std::cout << number << '\n';
}
```

Much simpler!

### How does it work?

```cpp
for (int number : numbers)
```

This means:

"For every element in `numbers`, make it available as `number`."

The loop automatically moves through the collection.

### The copying problem

Consider:

```cpp
for (int number : numbers)
{
    std::cout << number;
}
```

Here, each element is copied into `number`.

For integers, this is cheap.

For large objects, copying can be expensive.

### Using references

```cpp
for (int& number : numbers)
{
    number *= 2;
}
```

This modifies the original vector elements.

Example:

```cpp
std::vector<int> numbers{ 10, 20, 30 };

for (int& number : numbers)
{
    number *= 2;
}
```

The vector now contains:

```text
20, 40, 60
```

### Using const references

If we only want to read elements:

```cpp
for (const int& number : numbers)
{
    std::cout << number << '\n';
}
```

This avoids copying and prevents modification through `number`.

### Using `auto`

C++ can automatically determine the element type.

```cpp
for (auto number : numbers)
{
    std::cout << number;
}
```

Or:

```cpp
for (const auto& number : numbers)
{
    std::cout << number;
}
```

### Which version should you use?

| Syntax | Behavior |
|---|---|
| `for (auto x : v)` | Copies each element |
| `for (auto& x : v)` | References and can modify each element |
| `for (const auto& x : v)` | References without modifying |
| `for (const auto x : v)` | Makes a const copy |

**Recommended default:** Use `const auto&` when you only need to read elements, especially when the element type might be large.

Use `auto&` when you need to modify elements.

Use `auto` when you intentionally want a copy.

---

## 16.9 — Array Indexing and Length Using Enumerators

Sometimes, an array stores related information about a player or object.

For example:

```cpp
std::vector<int> playerStats{ 100, 50, 20 };
```

What do these numbers represent?

- 100 = Health
- 50 = Mana
- 20 = Stamina

Using raw indices makes the code difficult to understand.

### Using enumerators

We can use an unscoped enumeration to name each index.

```cpp
enum PlayerStats
{
    health,
    mana,
    stamina,
    max_stats
};
```

Now we can write:

```cpp
#include <iostream>
#include <vector>

enum PlayerStats
{
    health,
    mana,
    stamina,
    max_stats
};

int main()
{
    std::vector<int> stats{ 100, 50, 20 };

    std::cout << stats[health] << '\n';
    std::cout << stats[mana] << '\n';
    std::cout << stats[stamina] << '\n';
}
```

Because these are unscoped enumerators, they can be implicitly converted to integer indices.

### Why use `max_stats`?

The final enumerator tells us how many elements the collection should contain.

```cpp
enum PlayerStats
{
    health,
    mana,
    stamina,
    max_stats
};
```

The values are:

| Enumerator | Value |
|---|---:|
| `health` | 0 |
| `mana` | 1 |
| `stamina` | 2 |
| `max_stats` | 3 |

We can use this to create a vector of the correct size:

```cpp
std::vector<int> stats(max_stats);
```

This creates three integer elements.

### Using assertions

We can verify that the vector contains the expected number of elements.

```cpp
#include <cassert>
#include <vector>

enum PlayerStats
{
    health,
    mana,
    stamina,
    max_stats
};

int main()
{
    std::vector<int> stats{ 100, 50, 20 };

    assert(stats.size() == max_stats);
}
```

`assert()` checks a condition during debugging.

If the condition is false, the program reports an assertion failure and terminates.

Include `<cassert>` to use it.

**Important:** Assertions are mainly for checking programmer assumptions. They can be disabled when `NDEBUG` is defined, so don't use them as your only validation of user input.

---

## 16.10 — `std::vector` Resizing and Capacity

This is one of the most important lessons in the chapter.

### Fixed-size vs dynamic arrays

A fixed-size array has a size that cannot change after creation.

A dynamic array can change its size while the program runs.

`std::vector` is a dynamic array.

### Resizing a vector

We can change a vector's size using:

```cpp
resize()
```

Example:

```cpp
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> numbers{ 10, 20, 30 };

    numbers.resize(5);

    for (const auto& number : numbers)
    {
        std::cout << number << ' ';
    }
}
```

Output:

```text
10 20 30 0 0
```

The original elements remain unchanged.

The new integer elements are value-initialized to zero.

### Reducing vector size

```cpp
std::vector<int> numbers{ 10, 20, 30, 40, 50 };

numbers.resize(3);
```

Now the vector contains:

```text
10, 20, 30
```

The last two elements have been removed.

### What is capacity?

A vector has two important properties:

1. **Size:** How many elements currently exist.
2. **Capacity:** How many elements can fit in the currently allocated storage before another allocation is required.

Example:

```cpp
std::vector<int> numbers{ 10, 20, 30 };

std::cout << numbers.size() << '\n';
std::cout << numbers.capacity() << '\n';
```

Possible output:

```text
3
3
```

Capacity is at least the size, but the exact capacity can vary.

### Size vs capacity

Imagine a vector with:

```text
Size:     3
Capacity: 8
```

Conceptually:

```text
[10] [20] [30] [ ] [ ] [ ] [ ] [ ]
```

Only the first three positions contain vector elements.

The remaining allocated storage is available for future growth, but it does not contain accessible vector elements.

**Important:** You cannot access an element just because it is within the capacity.

For example, if the size is `3`, valid indices are still only `0`, `1`, and `2`.

### What is reallocation?

When a vector runs out of capacity and needs more storage, it may allocate a larger memory block.

This process is called **reallocation**.

Conceptually:

```text
Old memory:
[10] [20] [30]

New memory:
[10] [20] [30] [40] [ ] [ ] [ ]
```

The vector transfers or moves its elements into the new storage.

Reallocation can be expensive because the elements may need to be moved or copied.

It also invalidates pointers, references, and iterators referring to elements in the old storage.

### `reserve()`

We can request that a vector allocate enough capacity for a certain number of elements.

```cpp
std::vector<int> numbers{ 10, 20, 30 };

numbers.reserve(100);
```

This requests capacity for at least 100 elements.

But notice:

```cpp
numbers.size();     // Still 3
numbers.capacity(); // At least 100
```

`reserve()` changes capacity, not size.

### `resize()` vs `reserve()`

| Function | Changes size? | Changes capacity? |
|---|---|---|
| `resize(10)` | Yes | If necessary |
| `reserve(10)` | No | If necessary |

Use `resize()` when you need elements to exist and want to access them by index.

Use `reserve()` when you expect to add elements and want to reduce future reallocations.

### `shrink_to_fit()`

```cpp
numbers.shrink_to_fit();
```

This requests that the vector reduce its capacity to fit its current size.

It is a non-binding request, meaning the implementation is not required to reduce capacity.

---

## 16.11 — `std::vector` and Stack Behavior

A vector can also behave like a stack.

### What is a stack?

A stack follows the **LIFO** principle.

LIFO = Last In, First Out.

Imagine a stack of plates:

- You place a plate on top.
- You remove the top plate first.

The last plate added is the first plate removed.

### Adding elements with `push_back()`

```cpp
std::vector<int> numbers{};

numbers.push_back(10);
numbers.push_back(20);
numbers.push_back(30);
```

The vector now contains:

```text
10, 20, 30
```

Each `push_back()` adds an element to the end.

### Removing elements with `pop_back()`

```cpp
numbers.pop_back();
```

This removes the last element.

The vector now contains:

```text
10, 20
```

Important: `pop_back()` removes the element but does not return its value.

### Accessing the last element

Use:

```cpp
numbers.back();
```

Example:

```cpp
std::vector<int> numbers{ 10, 20, 30 };

std::cout << numbers.back();
```

Output:

```text
30
```

### Checking whether a vector is empty

Before calling `back()` or `pop_back()`, check that the vector is not empty.

```cpp
if (!numbers.empty())
{
    std::cout << numbers.back();
    numbers.pop_back();
}
```

Calling these operations on an empty vector is invalid.

### `push_back()` vs `emplace_back()`

Both add an element to the end of a vector.

```cpp
numbers.push_back(10);
numbers.emplace_back(20);
```

For simple values such as integers, they are effectively equivalent in normal use.

For class objects, `emplace_back()` can construct the object directly inside the vector.

Example:

```cpp
#include <string>
#include <vector>

int main()
{
    std::vector<std::string> names;

    names.push_back(std::string{ "Alex" });

    names.emplace_back("John");
}
```

`emplace_back("John")` constructs the string directly in the vector.

**Rule:**

- Use `push_back()` when you already have an object to add.
- Use `emplace_back()` when you want to construct a new object in place.

### Example: Simple stack

```cpp
#include <iostream>
#include <vector>

int main()
{
    std::vector<int> stack;

    stack.push_back(10);
    stack.push_back(20);
    stack.push_back(30);

    while (!stack.empty())
    {
        std::cout << stack.back() << '\n';
        stack.pop_back();
    }
}
```

Output:

```text
30
20
10
```

This demonstrates LIFO behavior.

---

## 16.12 — `std::vector<bool>`

Normally, a vector stores elements of the specified type.

For example:

```cpp
std::vector<int> numbers;
std::vector<double> values;
std::vector<std::string> names;
```

However, `std::vector<bool>` is special.

### What is special about it?

The C++ standard library provides a specialized implementation for:

```cpp
std::vector<bool>
```

Instead of storing each Boolean as an ordinary `bool` object, it can store Boolean values as individual bits to save memory.

For example:

```cpp
std::vector<bool> flags{ true, false, true, true };
```

This behaves like a collection of Boolean values in many ordinary situations.

### Why can it cause problems?

A normal vector element can be accessed through a reference to the actual element.

However, `std::vector<bool>` may return a special proxy object instead of a normal `bool&`.

This means some operations that work with other vectors do not work with `std::vector<bool>`.

For example, you cannot assume that taking the address of an element gives you a normal `bool*`.

### Recommendation

Generally, avoid `std::vector<bool>` unless you specifically want its bit-packed behavior.

Alternatives include:

```cpp
std::vector<char> flags;
```

Or:

```cpp
std::vector<std::uint8_t> flags;
```

Include `<cstdint>` for `std::uint8_t`.

If you need a dedicated collection of bits with bit-manipulation operations, consider `std::bitset` or other appropriate bit containers.

---

