# Chapter 12: Compound Types — References and Pointers

---

# 12.1 Introduction to Compound Data Types

So far, we have mostly worked with fundamental data types:

```cpp
int health{100};
double price{99.99};
char grade{'A'};
bool isAlive{true};
```

These types are useful, but they have limitations.

Imagine creating a game with 100 players.

Would you create 100 separate variables?

```cpp
int player1{100};
int player2{90};
int player3{80};

// And 97 more variables...
```

That would be inconvenient.

Or imagine storing a fraction:

```text
1/2
```

We need two related values:
- Numerator = 1
- Denominator = 2

It would be useful to group related data together.

This is where **compound data types** come in.

### What are compound data types?

Compound data types are types that are defined using other existing types.

Some examples:

| Compound type | Purpose |
|---|---|
| Functions | Group reusable operations |
| Arrays | Store multiple values |
| Pointers | Store memory addresses |
| References | Create aliases for existing objects |
| Structs | Group related data |
| Classes | Combine data and behavior |
| Enumerations | Represent named sets of values |

We will explore references and pointers in this chapter.

### Why are they important?

Imagine you have:

```cpp
int health{100};
```

You want a function to modify the player's health.

You could pass the value into a function, but that creates a copy.

What if you want to modify the original variable?

References and pointers allow us to work with existing objects indirectly.

---

# 12.2 Value Categories: lvalues and rvalues

Before learning references, we need to understand two important concepts:

- lvalues
- rvalues

Every C++ expression has two important properties:

1. Its type.
2. Its value category.

The value category helps determine how an expression can be used.

### 1. lvalue

An **lvalue** is an expression that refers to an identifiable object or function.

Example:

```cpp
int x{10};

x = 20;
```

Here, `x` is an lvalue because it refers to an existing object.

Other examples:

```cpp
int a{10};
int b{20};

a;
b;
```

Both `a` and `b` are lvalues.

An lvalue can generally appear on the left side of an assignment if it is modifiable.

### 2. rvalue

An **rvalue** is an expression that is not an lvalue.

Rvalues commonly represent temporary values.

Examples:

```cpp
10;
20;
5 + 3;
```

Consider:

```cpp
int x{10};

int y{5 + 3};
```

The expression `5 + 3` produces the temporary value `8`.

It does not refer to a named object that you can directly assign to.

### Compare lvalues and rvalues

```cpp
int x{10}; // x is an lvalue

int y{20}; // y is an lvalue

int result{x + y}; // x + y is an rvalue
```

The variables are lvalues.

The result of the addition is an rvalue.

### Why does this matter?

Consider:

```cpp
int x{10};

int& ref{x}; // Valid
```

A normal non-const lvalue reference can bind to an lvalue.

But:

```cpp
int& ref{10}; // Error
```

This fails because `10` is an rvalue.

### A useful distinction

C++ has more detailed value categories than just lvalues and rvalues.

The three main categories are:

- **lvalue:** An identifiable object or function.
- **prvalue:** A pure value, commonly a temporary result such as `10` or `x + y`.
- **xvalue:** An expiring value that still identifies an object, commonly encountered with move semantics.

Both prvalues and xvalues are rvalues.

For now, focus on recognizing ordinary lvalues and rvalues. We will explore more advanced value categories later.

---

# 12.3 Lvalue References

A reference is an alias for an existing object.

It gives another name to an already existing variable.

### Creating a reference

Syntax:

```cpp
data_type& reference_name{existing_variable};
```

Example:

```cpp
#include <iostream>

int main()
{
    int x{10};

    int& ref{x};

    std::cout << x << '\n';
    std::cout << ref << '\n';

    return 0;
}
```

Output:

```text
10
10
```

Here:

- `x` is the original variable.
- `ref` is a reference to `x`.

Both names refer to the same object.

### Modifying a variable through a reference

```cpp
#include <iostream>

int main()
{
    int x{10};

    int& ref{x};

    ref = 50;

    std::cout << x << '\n';

    return 0;
}
```

Output:

```text
50
```

Why?

Because `ref` is not a separate copy.

It is another name for `x`.

Changing `ref` changes the original variable.

### References cannot be reseated

Once a reference is initialized, it cannot be changed to refer to another object.

Example:

```cpp
int a{10};
int b{20};

int& ref{a};

ref = b;
```

You might think `ref` now refers to `b`.

But that is incorrect.

`ref = b` copies the value of `b` into the object referred to by `ref`.

So the result is:

```text
a = 20
b = 20
ref refers to a
```

The reference still refers to `a`.

### References must be initialized

This is invalid:

```cpp
int& ref; // Error
```

A reference must be initialized when it is created.

### Best practice

Place the ampersand next to the type:

```cpp
int& ref{x};
```

This makes it clear that the reference is part of the type.

### Dangling references

A dangling reference refers to an object that no longer exists.

Example:

```cpp
int& getReference()
{
    int x{10};

    return x; // Dangerous!
}
```

The local variable `x` is destroyed when the function finishes.

The returned reference is now dangling.

Using it causes undefined behavior.

**Remember:** Never return a reference to a local variable.

---

# 12.4 Lvalue References to const

Previously, we created normal references:

```cpp
int x{10};

int& ref{x};
```

We could use `ref` to modify `x`.

But what if we only want to read the value?

We can use a **reference to const**.

### Syntax

```cpp
const int& ref{variable};
```

Example:

```cpp
#include <iostream>

int main()
{
    int x{10};

    const int& ref{x};

    std::cout << ref << '\n';

    return 0;
}
```

Output:

```text
10
```

### Why use const references?

They allow us to access an existing object without copying it, while preventing modification through that reference.

Example:

```cpp
int x{100};

const int& ref{x};

ref = 200; // Error
```

We cannot modify the object through `ref`.

However, the original variable can still be modified through another non-const name:

```cpp
int x{100};

const int& ref{x};

x = 200;

std::cout << ref << '\n';
```

Output:

```text
200
```

The reference is const, but the original variable is not.

### const references can bind to rvalues

This is an important difference.

Normal reference:

```cpp
int& ref{10}; // Error
```

Const reference:

```cpp
const int& ref{10}; // Valid
```

C++ creates a temporary object to hold the value.

The lifetime of that temporary is extended to match the lifetime of the local reference.

### const references can bind to different objects

```cpp
int x{10};

const int a{20};

const int& ref1{x};
const int& ref2{a};
const int& ref3{30};
```

All three declarations are valid.

A const lvalue reference can bind to:

- Modifiable lvalues.
- Non-modifiable lvalues.
- Rvalues.

### Important distinction

| Reference type | Can modify through reference? | Can bind to rvalue? |
|---|---|---|
| `int&` | Yes | No |
| `const int&` | No | Yes |

---

# 12.5 Pass by Lvalue Reference

So far, when we pass arguments to functions, we usually pass them by value.

Example:

```cpp
void changeHealth(int health)
{
    health = 50;
}

int main()
{
    int playerHealth{100};

    changeHealth(playerHealth);

    std::cout << playerHealth << '\n';
}
```

Output:

```text
100
```

Why?

Because the function receives a copy of `playerHealth`.

Changing the copy does not affect the original variable.

### What is pass by reference?

Instead of passing a copy, we can pass a reference to the original variable.

Example:

```cpp
#include <iostream>

void changeHealth(int& health)
{
    health = 50;
}

int main()
{
    int playerHealth{100};

    changeHealth(playerHealth);

    std::cout << playerHealth << '\n';

    return 0;
}
```

Output:

```text
50
```

Now the function modifies the original variable.

### Understand the difference

Pass by value:

```cpp
void change(int value)
{
    value = 100;
}
```

Pass by reference:

```cpp
void change(int& value)
{
    value = 100;
}
```

The first modifies a copy.

The second modifies the original object.

### Example: Swapping two numbers

Without references, a normal function cannot swap the caller's variables by changing its local copies.

With references:

```cpp
#include <iostream>

void swapNumbers(int& a, int& b)
{
    int temp{a};

    a = b;
    b = temp;
}

int main()
{
    int x{10};
    int y{20};

    swapNumbers(x, y);

    std::cout << x << '\n';
    std::cout << y << '\n';

    return 0;
}
```

Output:

```text
20
10
```

### When should you use pass by reference?

Use it when:

- A function needs to modify the original argument.
- You want to avoid copying an object.
- The function needs direct access to the caller's variable.

### Important

A non-const lvalue reference cannot bind to a literal:

```cpp
void change(int& value)
{
    value = 100;
}

int main()
{
    change(10); // Error
}
```

The function requires an actual modifiable lvalue.

---

# 12.6 Pass by const Lvalue Reference

Sometimes a function needs to read an object but should not modify it.

Passing by value creates a copy.

Passing by non-const reference allows modification.

A better option is often **pass by const reference**.

### Example

```cpp
#include <iostream>
#include <string>

void displayName(const std::string& name)
{
    std::cout << "Player: " << name << '\n';
}

int main()
{
    std::string playerName{"Hero"};

    displayName(playerName);

    return 0;
}
```

The function receives a reference to the original string.

It does not create a copy of the string.

It also cannot modify the string through `name`.

### Why is this useful?

Consider a large object.

```cpp
void displayData(const std::string& data)
{
    std::cout << data << '\n';
}
```

If we passed the string by value:

```cpp
void displayData(std::string data)
{
    std::cout << data << '\n';
}
```

A copy would generally be created.

For large objects, copying can be expensive.

A const reference avoids that copy.

### What if we try modifying it?

```cpp
void displayData(const std::string& data)
{
    data = "Changed"; // Error
}
```

The compiler prevents modification.

### const reference can accept temporary values

```cpp
void display(const std::string& name)
{
    std::cout << name << '\n';
}

int main()
{
    display("Shadow Realms");
}
```

This works because a temporary `std::string` can be created and bound to the const reference.

### When should you use it?

A common rule of thumb:

| Situation | Recommended parameter |
|---|---|
| Small fundamental type such as `int` | Pass by value |
| Function must modify caller's variable | Pass by non-const reference |
| Large object that only needs to be read | Pass by const reference |

Modern C++ has additional considerations, but this is a good starting point.

---

# 12.7 Introduction to Pointers

Now we reach one of the most important concepts in C++.

**Pointers.**

A pointer is a variable that stores a memory address.

Let's understand this step by step.

### 1. Every variable occupies memory

Consider:

```cpp
int x{10};
```

When the program runs, memory is allocated for `x`.

For illustration, imagine that `x` is stored at memory address:

```text
0x1000
```

The actual address will be different on your computer.

### 2. Address-of operator (&)

C++ provides the address-of operator `&`.

It gives us the address of a variable.

```cpp
#include <iostream>

int main()
{
    int x{10};

    std::cout << x << '\n';
    std::cout << &x << '\n';

    return 0;
}
```

Output could look like:

```text
10
0x7ff...
```

The exact address changes between executions and systems.

### 3. Creating a pointer

A pointer stores an address.

Syntax:

```cpp
data_type* pointer_name;
```

Example:

```cpp
int x{10};

int* ptr{&x};
```

Let's understand:

- `int*` means pointer to an integer.
- `ptr` is the pointer variable.
- `&x` obtains the address of `x`.

Now `ptr` stores the address of `x`.

### 4. Dereference operator (*)

The dereference operator accesses the object stored at the address held by a pointer.

Example:

```cpp
#include <iostream>

int main()
{
    int x{10};

    int* ptr{&x};

    std::cout << *ptr << '\n';

    return 0;
}
```

Output:

```text
10
```

Why?

- `ptr` stores the address of `x`.
- `*ptr` accesses the value at that address.
- The value is `10`.

### 5. Modifying a variable through a pointer

```cpp
#include <iostream>

int main()
{
    int x{10};

    int* ptr{&x};

    *ptr = 50;

    std::cout << x << '\n';

    return 0;
}
```

Output:

```text
50
```

We modified `x` through the pointer.

### Visual representation

<pre>
Variable x
+---------+
|   10    |
+---------+
  Address: 0x1000

Pointer ptr
+---------+
| 0x1000  |
+---------+
     |
     +-----------> x
</pre>

### Difference between & and *

| Operator | Meaning |
|---|---|
| `&x` | Get the address of x |
| `*ptr` | Access the object at the address stored in ptr |

### Reference vs pointer

```cpp
int x{10};

int& ref{x};

int* ptr{&x};
```

Both provide indirect access to `x`, but they behave differently.

| Reference | Pointer |
|---|---|
| Must be initialized | Should be initialized |
| Cannot be reseated | Can point somewhere else |
| Cannot be null | Can be null |
| Accesses object directly through alias | Requires dereferencing with `*` |
| Is not an object itself | Is an object |

**Remember:** A pointer stores an address, not the actual value of the variable it points to.

---

# 12.8 Null Pointers

A pointer does not always have to point to a valid object.

Sometimes we want a pointer to represent the absence of an object.

This is called a **null pointer**.

### Creating a null pointer

Use `nullptr`.

```cpp
int* ptr{nullptr};
```

This pointer does not point to any object.

You can also value-initialize a pointer:

```cpp
int* ptr{};
```

This creates a null pointer.

### Checking whether a pointer is null

```cpp
#include <iostream>

int main()
{
    int* ptr{nullptr};

    if (ptr == nullptr)
    {
        std::cout << "Pointer is null\n";
    }

    return 0;
}
```

Output:

```text
Pointer is null
```

You can also write:

```cpp
if (!ptr)
{
    std::cout << "Pointer is null\n";
}
```

Or:

```cpp
if (ptr)
{
    std::cout << "Pointer is not null\n";
}
```

### Assigning a valid address later

```cpp
#include <iostream>

int main()
{
    int x{50};

    int* ptr{nullptr};

    ptr = &x;

    std::cout << *ptr << '\n';

    return 0;
}
```

Output:

```text
50
```

Initially, the pointer is null.

Later, it stores the address of `x`.

### Dangerous: Dereferencing a null pointer

```cpp
int* ptr{nullptr};

std::cout << *ptr; // Undefined behavior
```

This is invalid because the pointer does not point to a valid object.

### Wild pointers

A pointer that has not been initialized is sometimes called a wild pointer.

Example:

```cpp
int* ptr; // Uninitialized
```

It may contain an indeterminate address.

Dereferencing it can cause undefined behavior.

Always initialize pointers.

### Dangling pointers

A dangling pointer holds the address of an object that no longer exists.

Example:

```cpp
int* ptr{};

{
    int x{10};

    ptr = &x;
}

// x no longer exists.
// ptr is now dangling.
```

Checking whether `ptr` is non-null does not make it valid.

**Best practice:** A pointer should either hold the address of a valid object or be `nullptr`.

---

# 12.9 Pointers and const

Now let's combine pointers with `const`.

There are three important declarations:

1. Pointer to const.
2. Const pointer.
3. Const pointer to const.

These are easy to confuse.

### 1. Pointer to const

```cpp
const int* ptr;
```

This means the pointer points to a constant integer.

You cannot modify the value through the pointer.

Example:

```cpp
int x{10};

const int* ptr{&x};

// *ptr = 20; // Error
```

However, the pointer itself can point somewhere else.

```cpp
int x{10};
int y{20};

const int* ptr{&x};

ptr = &y; // Valid
```

### 2. Const pointer

```cpp
int* const ptr{&x};
```

This means the pointer itself is constant.

It cannot be changed to point somewhere else.

But the value it points to can be modified.

Example:

```cpp
int x{10};

int* const ptr{&x};

*ptr = 50; // Valid
```

But:

```cpp
int y{20};

ptr = &y; // Error
```

### 3. Const pointer to const

```cpp
const int* const ptr{&x};
```

Both are constant:

- Pointer address cannot change.
- Value cannot be modified through the pointer.

Example:

```cpp
int x{10};

const int* const ptr{&x};

// *ptr = 20; // Error
// ptr = nullptr; // Error
```

### Comparison table

| Declaration | Change pointer address? | Modify value through pointer? |
|---|---|---|
| `int* ptr` | Yes | Yes |
| `const int* ptr` | Yes | No |
| `int* const ptr` | No | Yes |
| `const int* const ptr` | No | No |

### Easy trick to remember

```cpp
const int* ptr;
```

Read it as:

Pointer to a const integer.

```cpp
int* const ptr;
```

Read it as:

A const pointer to an integer.

The position of `const` matters.

---

# 12.10 Pass by Address

We previously learned pass by value and pass by reference.

Now let's learn **pass by address**.

Instead of passing the actual object, we pass its memory address to a function.

### Example

```cpp
#include <iostream>

void changeHealth(int* health)
{
    *health = 50;
}

int main()
{
    int playerHealth{100};

    changeHealth(&playerHealth);

    std::cout << playerHealth << '\n';

    return 0;
}
```

Output:

```text
50
```

Let's understand the flow.

**Step 1:**

```cpp
int playerHealth{100};
```

We create the original variable.

**Step 2:**

```cpp
changeHealth(&playerHealth);
```

We pass its address.

**Step 3:**

```cpp
void changeHealth(int* health)
```

The function receives a pointer containing that address.

**Step 4:**

```cpp
*health = 50;
```

We dereference the pointer and modify the original object.

### Pass by value vs reference vs address

| Method | Function parameter | Function call |
|---|---|---|
| Pass by value | `int value` | `function(x)` |
| Pass by reference | `int& value` | `function(x)` |
| Pass by address | `int* value` | `function(&x)` |

### What is the difference?

**Pass by value:**

A copy is passed.

**Pass by reference:**

A reference is bound to the original object.

**Pass by address:**

A pointer containing the object's address is passed by value.

The function can dereference the pointer to access the original object.

### Pass by const address

If you only need to read the value:

```cpp
void displayHealth(const int* health)
{
    std::cout << *health << '\n';
}
```

This prevents modification through the pointer.

### Important

A pointer parameter can be null.

So check before dereferencing if null is a possible argument:

```cpp
void displayHealth(const int* health)
{
    if (health)
    {
        std::cout << *health << '\n';
    }
}
```

---

# 12.11 Pass by Address (Part 2)

This lesson covers optional pointer arguments and changing pointers through functions.

### 1. Optional arguments using nullptr

Suppose we have a function that displays a player's ID.

Sometimes the ID is available, sometimes it is not.

We can use a pointer with a default value of `nullptr`.

```cpp
#include <iostream>

void displayID(const int* id = nullptr)
{
    if (id)
    {
        std::cout << "Player ID: " << *id << '\n';
    }
    else
    {
        std::cout << "Player ID is unknown\n";
    }
}

int main()
{
    int playerID{101};

    displayID();
    displayID(&playerID);

    return 0;
}
```

Output:

```text
Player ID is unknown
Player ID: 101
```

This works because:

- No argument means the pointer defaults to `nullptr`.
- Passing an address allows the function to access the ID.

### 2. Changing a pointer inside a function

Consider:

```cpp
#include <iostream>

void nullify(int* ptr)
{
    ptr = nullptr;
}

int main()
{
    int x{10};

    int* ptr{&x};

    nullify(ptr);

    if (ptr)
    {
        std::cout << "Pointer is not null\n";
    }

    return 0;
}
```

Output:

```text
Pointer is not null
```

Why?

Because the pointer is passed by value.

The function receives a copy of the pointer.

Changing that copy does not change the original pointer.

### 3. Changing the original pointer using a reference to a pointer

If we want the function to modify the original pointer, we can pass the pointer by reference.

```cpp
#include <iostream>

void nullify(int*& ptr)
{
    ptr = nullptr;
}

int main()
{
    int x{10};

    int* ptr{&x};

    nullify(ptr);

    if (!ptr)
    {
        std::cout << "Pointer is now null\n";
    }

    return 0;
}
```

Output:

```text
Pointer is now null
```

Understand this declaration:

```cpp
int*& ptr
```

It means:

A reference to a pointer to an integer.

The function parameter is now an alias for the original pointer variable.

Therefore, changing it changes the original pointer.

### 4. Why use nullptr instead of 0 or NULL?

Older C++ code sometimes used:

```cpp
int* ptr{0};
```

or:

```cpp
int* ptr{NULL};
```

Modern C++ recommends:

```cpp
int* ptr{nullptr};
```

Why?

`0` is an integer literal, and `NULL` is a macro whose definition can vary.

They can cause ambiguity with overloaded functions.

Example:

```cpp
#include <iostream>

void print(int value)
{
    std::cout << "Integer\n";
}

void print(int* ptr)
{
    std::cout << "Pointer\n";
}

int main()
{
    print(0);        // Calls print(int)
    print(nullptr);  // Calls print(int*)
}
```

`nullptr` has a dedicated null-pointer type and clearly represents a null pointer.

**Remember:** Always use `nullptr` for null pointers in modern C++.

---

# 12.12 Return by Reference and Return by Address

Functions normally return values.

Example:

```cpp
int getHealth()
{
    return 100;
}
```

But C++ also allows functions to return references and pointers.

### 1. Return by reference

A function can return a reference to an existing object.

Example:

```cpp
#include <iostream>

int& getValue(int& value)
{
    return value;
}

int main()
{
    int x{10};

    getValue(x) = 50;

    std::cout << x << '\n';

    return 0;
}
```

Output:

```text
50
```

Why?

The function returns a reference to the original variable.

So this:

```cpp
getValue(x) = 50;
```

modifies `x`.

### Important: Never return a reference to a local variable

Incorrect:

```cpp
int& getValue()
{
    int x{10};

    return x; // Dangerous!
}
```

The local variable is destroyed when the function ends.

The returned reference becomes dangling.

### Safe return by reference

Returning a reference to a function parameter passed by reference is safe as long as the caller's object remains alive.

```cpp
int& getValue(int& value)
{
    return value;
}
```

### 2. Return by address

A function can also return a pointer.

Example:

```cpp
int* getPointer(int& value)
{
    return &value;
}

int main()
{
    int x{10};

    int* ptr{getPointer(x)};

    std::cout << *ptr << '\n';
}
```

Output:

```text
10
```

The function returns the address of the existing variable.

### Dangerous: Returning the address of a local variable

Incorrect:

```cpp
int* getPointer()
{
    int x{10};

    return &x; // Dangerous!
}
```

When the function finishes, `x` is destroyed.

The returned pointer becomes dangling.

### Summary

| Return type | Meaning |
|---|---|
| `int` | Returns a copy of an integer |
| `int&` | Returns a reference to an existing integer |
| `int*` | Returns a pointer to an integer |

**Best practice:** Only return references or pointers when the object they refer to will remain alive for as long as the caller needs it.

---

# 12.13 In and Out Parameters

When designing functions, it is useful to understand what role each parameter plays.

There are three common parameter categories:

1. In parameters.
2. Out parameters.
3. In-out parameters.

### 1. In parameters

An in parameter provides data to the function.

The function reads the value but does not need to modify the caller's object.

Example:

```cpp
void displayHealth(const int& health)
{
    std::cout << health << '\n';
}
```

The parameter is read-only.

For small types like `int`, passing by value is usually simpler:

```cpp
void displayHealth(int health)
{
    std::cout << health << '\n';
}
```

### 2. Out parameters

An out parameter allows a function to provide a result through an argument.

Example:

```cpp
void getPlayerStats(int& health, int& gold)
{
    health = 100;
    gold = 50;
}

int main()
{
    int playerHealth{};
    int playerGold{};

    getPlayerStats(playerHealth, playerGold);

    std::cout << playerHealth << '\n';
    std::cout << playerGold << '\n';
}
```

The function writes values into the caller's variables.

### 3. In-out parameters

An in-out parameter is both read and modified by the function.

Example:

```cpp
void takeDamage(int& health, int damage)
{
    health -= damage;

    if (health < 0)
    {
        health = 0;
    }
}
```

The function reads the existing health and changes it.

### How should we choose?

| Parameter purpose | Common choice |
|---|---|
| Small input value | Pass by value |
| Large read-only object | Pass by const reference |
| Modify caller's object | Pass by non-const reference |
| Optional object or nullable input | Pass by pointer |
| Modify which object a pointer refers to | Reference to pointer |

### Important design principle

Functions should communicate their intentions clearly.

For example:

```cpp
void displayPlayer(const Player& player);
```

This suggests that the function reads the player.

Whereas:

```cpp
void damagePlayer(Player& player);
```

This suggests that the function modifies the player.

---

# 12.14 Type Deduction with Pointers, References, and const

In Chapter 10, we learned about `auto`.

Now let's understand how `auto` behaves when pointers, references, and `const` are involved.

### 1. auto with references

```cpp
int x{10};

int& ref{x};

auto value{ref};
```

What is the type of `value`?

It is `int`, not `int&`.

By default, `auto` drops references.

Therefore:

```cpp
value = 50;
```

does not change `x`.

### 2. Preserve the reference using auto&

```cpp
int x{10};

int& ref{x};

auto& value{ref};

value = 50;
```

Now `value` is a reference to `x`.

So `x` becomes `50`.

### 3. auto with const

```cpp
const int x{10};

auto value{x};
```

The type of `value` is `int`.

The top-level `const` is dropped.

If you want to preserve const:

```cpp
const auto value{x};
```

### 4. const auto&

This is particularly useful when you want a read-only reference.

```cpp
int x{10};

const auto& ref{x};
```

The reference cannot modify `x`.

### 5. auto with pointers

```cpp
int x{10};

int* ptr{&x};

auto value{ptr};
```

The type of `value` is `int*`.

It copies the pointer.

Both pointers point to the same object.

### 6. auto* explicitly

```cpp
int x{10};

auto* ptr{&x};
```

The compiler deduces that `ptr` is an `int*`.

### 7. const pointer deduction

```cpp
int x{10};

const int* ptr{&x};

auto value{ptr};
```

The type of `value` is `const int*`.

The pointed-to `const` is preserved.

### Quick reference table

Assume:

```cpp
int x{10};

const int cx{20};

int* ptr{&x};

const int* cptr{&x};
```

| Declaration | Deduced type |
|---|---|
| `auto a{x};` | `int` |
| `auto& a{x};` | `int&` |
| `const auto& a{x};` | `const int&` |
| `auto a{cx};` | `int` |
| `const auto a{cx};` | `const int` |
| `auto a{ptr};` | `int*` |
| `auto* a{&x};` | `int*` |
| `auto a{cptr};` | `const int*` |

### Best practice

Use:

```cpp
const auto& value{object};
```

when you want to read an object without copying it.

Use:

```cpp
auto& value{object};
```

when you want to modify the original object.

Use:

```cpp
auto value{object};
```

when you want a separate copy.

---

# 12.15 std::optional

Sometimes a function may or may not be able to return a value.

For example, imagine a function that divides two integers.

```cpp
int divide(int a, int b)
{
    return a / b;
}
```

What happens if `b` is zero?

Integer division by zero has undefined behavior.

We need a way to represent:

- A valid result.
- No result.

C++ provides `std::optional` for this.

### What is std::optional?

`std::optional` is a standard library type that may contain a value or may contain no value.

It was introduced in C++17.

Include:

```cpp
#include <optional>
```

### Creating an optional value

```cpp
#include <iostream>
#include <optional>

int main()
{
    std::optional<int> value{10};

    std::cout << *value << '\n';

    return 0;
}
```

Output:

```text
10
```

The optional contains the integer `10`.

### Creating an empty optional

```cpp
std::optional<int> value{};
```

This optional contains no value.

You can also write:

```cpp
std::optional<int> value{std::nullopt};
```

`std::nullopt` represents an empty optional.

### Checking whether an optional contains a value

Use:

```cpp
value.has_value()
```

Example:

```cpp
#include <iostream>
#include <optional>

int main()
{
    std::optional<int> value{10};

    if (value.has_value())
    {
        std::cout << "Value exists\n";
    }
    else
    {
        std::cout << "No value\n";
    }

    return 0;
}
```

You can also use it directly in an `if`:

```cpp
if (value)
{
    std::cout << "Value exists\n";
}
```

### Getting the value

There are two common ways:

```cpp
*value
```

or:

```cpp
value.value()
```

However, make sure the optional contains a value first.

Dereferencing an empty optional causes undefined behavior.

Calling `.value()` on an empty optional throws `std::bad_optional_access`.

### Using value_or()

You can provide a fallback value.

```cpp
std::optional<int> score{};

int finalScore{score.value_or(0)};
```

Since the optional is empty, `finalScore` becomes `0`.

### Example: Safe division

Let's build a proper division function.

```cpp
#include <iostream>
#include <optional>

std::optional<double> divide(double a, double b)
{
    if (b == 0.0)
    {
        return std::nullopt;
    }

    return a / b;
}

int main()
{
    std::optional<double> result{divide(10.0, 2.0)};

    if (result)
    {
        std::cout << "Result: " << *result << '\n';
    }
    else
    {
        std::cout << "Division failed\n";
    }

    return 0;
}
```

Output:

```text
Result: 5
```

Now try:

```cpp
divide(10.0, 0.0);
```

The function returns an empty optional.

The caller can detect the failure without crashing.

### Why is optional better than using -1?

Previously, we might have written:

```cpp
int divide(int a, int b)
{
    if (b == 0)
    {
        return -1;
    }

    return a / b;
}
```

But `-1` might be a valid result.

This creates ambiguity.

With `std::optional`, the function clearly communicates whether a result exists.

### Important limitations

- `std::optional` can contain one value or no value.
- It does not explain why an operation failed.
- You must check that a value exists before dereferencing it.
- `std::optional<T>` contains its own `T` value; it is not a reference to some other object.

If you need to return detailed error information, other tools such as `std::expected` (C++23) may be more appropriate.

### When should you use std::optional?

Use it when:

- A function might not produce a result.
- A value is genuinely optional.
- A sentinel value would be ambiguous.
- You want the caller to handle the absence of a result.

---
