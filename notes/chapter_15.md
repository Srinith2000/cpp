# Chapter 15 — More on Classes

---

# 15.1 The Hidden `this` Pointer and Member Function Chaining

## 1. What is `this`?

In Chapter 14, we learned that member functions operate on the object they are called on.

Consider:

```cpp
class Player
{
private:
    int m_health { 100 };

public:
    void takeDamage(int damage)
    {
        m_health -= damage;
    }
};
```

When we write:

```cpp
Player player {};

player.takeDamage(20);
```

How does `takeDamage()` know which player's health to modify?

C++ provides a special pointer called `this`.

`this` holds the address of the current object on which the member function was called.

We can rewrite the function:

```cpp
void takeDamage(int damage)
{
    this->m_health -= damage;
}
```

Here:

```cpp
this->m_health
```

means the `m_health` member belonging to the current object.

## 2. Understanding `this`

Inside a non-static member function:

- `this` points to the current object.
- It is automatically available.
- You do not pass it as an argument.
- It cannot be reassigned to point to another object.

Technically:

- In a non-const member function, `this` behaves like a const pointer to a non-const object.
- In a const member function, `this` behaves like a const pointer to a const object.

## 3. Why use `this`?

One common use is resolving naming conflicts.

```cpp
class Player
{
private:
    int m_health {};

public:
    void setHealth(int health)
    {
        this->m_health = health;
    }
};
```

Here:
- `health` is the parameter.
- `m_health` is the member variable.
- `this->m_health` explicitly identifies the member.

Another example:

```cpp
class Player
{
private:
    int m_gold {};

public:
    void addGold(int m_gold)
    {
        this->m_gold += m_gold;
    }
};
```

The parameter and member have the same name, so `this->` helps distinguish them.

## 4. Returning `*this`

Sometimes we want a member function to return the current object.

Remember:

- `this` is a pointer.
- `*this` dereferences the pointer.
- Therefore, `*this` refers to the current object.

Example:

```cpp
class Player
{
private:
    int m_gold {};

public:
    Player& addGold(int amount)
    {
        m_gold += amount;
        return *this;
    }
};
```

Notice the return type:

```cpp
Player&
```

We return a reference to the current object instead of creating a copy.

## 5. Member Function Chaining

Returning `*this` allows us to chain multiple function calls.

```cpp
class Player
{
private:
    int m_health { 100 };
    int m_gold {};

public:
    Player& takeDamage(int damage)
    {
        m_health -= damage;
        return *this;
    }

    Player& addGold(int amount)
    {
        m_gold += amount;
        return *this;
    }

    void display() const
    {
        std::cout << "Health: " << m_health << '\n';
        std::cout << "Gold: " << m_gold << '\n';
    }
};
```

Usage:

```cpp
Player player {};

player.takeDamage(20).addGold(50).display();
```

Each function returns the same Player object, allowing another member function to be called on it.

**Remember:** Return `*this` by reference when you want to support chaining without copying the object.

---

# 15.2 Classes and Header Files

In Chapter 14, we wrote classes and their member functions in the same file.

For larger programs, this becomes difficult to maintain.

C++ programs commonly separate class declarations and implementations into different files.

## 1. Header file (.h)

A header file generally contains:

- Class declarations.
- Member function declarations.
- Necessary type declarations.
- Inline or template definitions when required.

Example: `Player.h`

```cpp
#ifndef PLAYER_H
#define PLAYER_H

class Player
{
private:
    int m_health { 100 };
    int m_gold {};

public:
    void takeDamage(int damage);
    void addGold(int amount);
    void display() const;
};

#endif
```

## 2. Source file (.cpp)

The source file contains the implementations of the member functions.

Example: `Player.cpp`

```cpp
#include <iostream>
#include "Player.h"

void Player::takeDamage(int damage)
{
    if (damage > 0)
        m_health -= damage;
}

void Player::addGold(int amount)
{
    if (amount > 0)
        m_gold += amount;
}

void Player::display() const
{
    std::cout << "Health: " << m_health << '\n';
    std::cout << "Gold: " << m_gold << '\n';
}
```

Notice:

```cpp
void Player::takeDamage(int damage)
```

The scope resolution operator `::` tells the compiler that this function belongs to the `Player` class.

## 3. Main file

Example: `main.cpp`

```cpp
#include <iostream>
#include "Player.h"

int main()
{
    Player player {};

    player.takeDamage(20);
    player.addGold(50);
    player.display();
}
```

The main file includes the header so that it knows the class declaration.

## 4. Header guards

Why do we use:

```cpp
#ifndef PLAYER_H
#define PLAYER_H

// Class declaration

#endif
```

Header guards prevent the same header from being included multiple times in a single translation unit.

Another common approach is:

```cpp
#pragma once
```

Example:

```cpp
#pragma once

class Player
{
public:
    void display() const;
};
```

`#pragma once` is widely supported by modern compilers, including GCC and MinGW.

## 5. Why not put everything in the header?

If we define ordinary non-inline, non-template functions in a header and include that header in multiple `.cpp` files, we can violate the One Definition Rule and get linker errors.

A common organization is:

| File | Responsibility |
|---|---|
| `Player.h` | Class declaration |
| `Player.cpp` | Member function definitions |
| `main.cpp` | Program entry point and usage |

Small functions can be defined inside the class definition. Such functions are implicitly inline.

Template definitions generally need to be visible where they are instantiated, so they are commonly placed in headers.

## 6. Example CMake project structure

```text
ShadowRealms/
│
├── CMakeLists.txt
│
├── include/
│   └── Player.h
│
└── src/
    ├── Player.cpp
    └── main.cpp
```

Example CMake configuration:

```cmake
cmake_minimum_required(VERSION 3.20)

project(ShadowRealms)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ShadowRealms
    src/main.cpp
    src/Player.cpp
)

target_include_directories(ShadowRealms PRIVATE include)
```

---

# 15.3 Nested Types (Member Types)

A nested type is a type declared inside another class.

Why would we do this?

Sometimes a type is only meaningful in the context of another class.

For example, a `Player` might have its own set of states:

- Alive
- Dead
- Paused

Instead of declaring the enum globally, we can declare it inside the Player class.

## 1. Creating a nested type

```cpp
class Player
{
public:
    enum class State
    {
        alive,
        dead,
        paused
    };
};
```

Now `State` belongs to the `Player` class.

To use it:

```cpp
Player::State currentState { Player::State::alive };
```

Notice the scope resolution operator.

## 2. Nested structs

We can also nest structs.

```cpp
class Player
{
public:
    struct Position
    {
        int x {};
        int y {};
    };

private:
    Position m_position {};
};
```

Usage:

```cpp
Player::Position position { 10, 20 };
```

## 3. Nested type aliases

We can also declare aliases inside classes.

```cpp
class Player
{
public:
    using Health = int;

private:
    Health m_health { 100 };
};
```

Here, `Health` is an alias for `int`.

## 4. Access control for nested types

Nested types follow the access rules of the class.

Example:

```cpp
class Player
{
private:
    enum class State
    {
        alive,
        dead
    };
};
```

Outside code cannot directly use `Player::State` because it is private.

If we want outside code to access the nested type, declare it under `public:`.

**Remember:** Nested types help keep related types organized and prevent unnecessary global declarations.

---

# 15.4 Introduction to Destructors

A constructor initializes an object when it is created.

But what happens when an object is destroyed?

C++ provides a special member function called a destructor.

## 1. What is a destructor?

A destructor is a special member function that is automatically called when an object is destroyed.

Its main purpose is cleanup.

Syntax:

```cpp
~ClassName()
{
    // Cleanup code
}
```

Example:

```cpp
#include <iostream>

class Player
{
public:
    Player()
    {
        std::cout << "Player created\n";
    }

    ~Player()
    {
        std::cout << "Player destroyed\n";
    }
};

int main()
{
    Player player {};
}
```

Output:

```text
Player created
Player destroyed
```

The destructor runs automatically when the object goes out of scope.

## 2. Destructor rules

A destructor:

- Has the same name as its class, preceded by `~`.
- Has no return type.
- Takes no parameters.
- Cannot be overloaded.
- Is called automatically when the object is destroyed.

Example:

```cpp
class Player
{
public:
    ~Player()
    {
        // Cleanup
    }
};
```

## 3. When are destructors called?

For a local object:

```cpp
int main()
{
    Player player {};

    std::cout << "Inside main\n";
}
```

The destructor runs when execution leaves the scope of `player`.

For multiple local objects:

```cpp
int main()
{
    Player p1 {};
    Player p2 {};
    Player p3 {};
}
```

Destruction happens in reverse order of construction:

```text
p3 destroyed
p2 destroyed
p1 destroyed
```

## 4. Why do we need destructors?

Imagine a class that owns a resource:
- A dynamically allocated memory block.
- An open file.
- A network connection.
- A mutex lock.

When the object is destroyed, the resource may need to be released.

Example concept:

```cpp
class FileManager
{
public:
    FileManager()
    {
        std::cout << "Opening file\n";
    }

    ~FileManager()
    {
        std::cout << "Closing file\n";
    }
};
```

The destructor is called automatically when the FileManager object is destroyed.

## 5. RAII

RAII stands for **Resource Acquisition Is Initialization**.

The basic idea:

1. Acquire a resource when an object is initialized.
2. Let the object own that resource.
3. Release the resource when the object is destroyed.

This is one of the most important C++ programming principles.

Modern C++ uses RAII heavily through types such as:

- `std::string`
- `std::vector`
- `std::unique_ptr`
- `std::lock_guard`
- File stream objects

For example:

```cpp
#include <memory>

int main()
{
    auto ptr { std::make_unique<int>(100) };
}
```

When `ptr` goes out of scope, the managed memory is released automatically.

**Best practice:** Prefer RAII and standard library resource-managing types instead of manually managing resources with raw pointers.

---

# 15.5 Class Templates with Member Functions

In Chapter 13, we learned how to create class templates.

Example:

```cpp
template <typename T>
struct Box
{
    T value {};
};
```

Now we will add member functions to class templates.

## 1. Member functions inside a class template

```cpp
#include <iostream>

template <typename T>
class Box
{
private:
    T m_value {};

public:
    void setValue(T value)
    {
        m_value = value;
    }

    T getValue() const
    {
        return m_value;
    }
};

int main()
{
    Box<int> box {};

    box.setValue(100);

    std::cout << box.getValue();
}
```

The member functions can use the template parameter `T`.

For example:

```cpp
void setValue(T value)
```

If we create:

```cpp
Box<int> box {};
```

Then `T` becomes `int`.

If we create:

```cpp
Box<double> box {};
```

Then `T` becomes `double`.

## 2. Defining member functions outside the class

For a class template, we must provide the template declaration again when defining member functions outside the class.

Example:

```cpp
template <typename T>
class Box
{
private:
    T m_value {};

public:
    void setValue(T value);
    T getValue() const;
};
```

Definitions:

```cpp
template <typename T>
void Box<T>::setValue(T value)
{
    m_value = value;
}

template <typename T>
T Box<T>::getValue() const
{
    return m_value;
}
```

Notice:

```cpp
Box<T>::setValue
```

We must use `Box<T>` rather than simply `Box`.

## 3. Complete example

```cpp
#include <iostream>

template <typename T>
class Box
{
private:
    T m_value {};

public:
    void setValue(T value);
    T getValue() const;
};

template <typename T>
void Box<T>::setValue(T value)
{
    m_value = value;
}

template <typename T>
T Box<T>::getValue() const
{
    return m_value;
}

int main()
{
    Box<int> integerBox {};
    integerBox.setValue(10);

    Box<double> doubleBox {};
    doubleBox.setValue(5.5);

    std::cout << integerBox.getValue() << '\n';
    std::cout << doubleBox.getValue() << '\n';
}
```

## 4. Where should template definitions go?

Template definitions usually need to be visible when the compiler instantiates the template.

Therefore, a common approach is to put the complete class template and its member function definitions in a header file.

**Remember:** When defining a member function outside a class template, repeat the template declaration and use `ClassName<T>::functionName`.

---

# 15.6 Static Member Variables

Until now, each object has had its own member variables.

Example:

```cpp
class Player
{
public:
    int m_health { 100 };
};
```

If we create three players:

```cpp
Player p1 {};
Player p2 {};
Player p3 {};
```

Each player has a separate health variable.

But what if we want a variable shared by every Player object?

This is where static member variables are useful.

## 1. What is a static member variable?

A static member variable belongs to the class itself rather than to individual objects.

All objects share the same static member variable.

Example:

```cpp
class Player
{
public:
    inline static int playerCount {};
};
```

Now:

```cpp
int main()
{
    Player p1 {};
    Player p2 {};

    Player::playerCount = 2;
}
```

The variable is shared.

## 2. Counting objects

We can use a static variable to count how many Player objects exist.

```cpp
#include <iostream>

class Player
{
public:
    inline static int playerCount {};

    Player()
    {
        ++playerCount;
    }

    ~Player()
    {
        --playerCount;
    }
};

int main()
{
    Player p1 {};
    Player p2 {};

    std::cout << Player::playerCount << '\n'; // 2

    {
        Player p3 {};
        std::cout << Player::playerCount << '\n'; // 3
    }

    std::cout << Player::playerCount << '\n'; // 2
}
```

The destructor decreases the count when an object is destroyed.

## 3. Accessing static members

Prefer accessing static members using the class name:

```cpp
Player::playerCount
```

Instead of:

```cpp
p1.playerCount
```

The first makes it clear that the variable belongs to the class.

## 4. Defining static members outside the class

Before C++17, a common approach was:

Inside the header:

```cpp
class Player
{
public:
    static int playerCount;
};
```

In one source file:

```cpp
int Player::playerCount {};
```

Since C++17, we can use an inline static variable:

```cpp
class Player
{
public:
    inline static int playerCount {};
};
```

This can be initialized directly inside the class definition.

**Remember:** Static member variables are shared by all objects of a class.

---

# 15.7 Static Member Functions

A static member function belongs to the class rather than to a particular object.

It can be called without creating an object.

## 1. Creating a static member function

Use the `static` keyword.

```cpp
class Player
{
public:
    static void displayMessage()
    {
        std::cout << "Welcome to Shadow Realms\n";
    }
};
```

Calling it:

```cpp
int main()
{
    Player::displayMessage();
}
```

No Player object is needed.

## 2. Static functions cannot access non-static members directly

Consider:

```cpp
class Player
{
private:
    int m_health { 100 };

public:
    static void displayHealth()
    {
        // std::cout << m_health; // Error
    }
};
```

Why?

Because a static member function does not have a current object.

There is no implicit object and no `this` pointer.

It cannot directly access non-static members.

## 3. Static functions can access static members

```cpp
class Player
{
private:
    inline static int m_playerCount {};

public:
    static int getPlayerCount()
    {
        return m_playerCount;
    }
};
```

Usage:

```cpp
std::cout << Player::getPlayerCount();
```

## 4. When should we use static member functions?

Use them when a function:
- Belongs logically to the class.
- Does not need a particular object.
- Works with static class data.
- Provides a class-level utility.

Example:

```cpp
class Player
{
public:
    static int getDefaultHealth()
    {
        return 100;
    }
};
```

Usage:

```cpp
int health { Player::getDefaultHealth() };
```

**Remember:** Static member functions do not have a `this` pointer.

---

# 15.8 Friend Non-Member Functions

Normally, private members can only be accessed by member functions and friends.

Sometimes we want an ordinary non-member function to access private members.

C++ provides the `friend` keyword.

## 1. What is a friend function?

A friend function is a non-member function that has permission to access the private and protected members of a class.

Example:

```cpp
#include <iostream>

class Player
{
private:
    int m_health { 100 };

public:
    friend void displayHealth(const Player& player);
};

void displayHealth(const Player& player)
{
    std::cout << player.m_health;
}
```

Although `displayHealth()` is not a member function, it can access `m_health`.

## 2. Important points

- A friend function is not a member of the class.
- It does not have a `this` pointer.
- It can access private and protected members.
- Friendship must be explicitly granted by the class.

## 3. Why use friend functions?

Friend functions are useful when an operation naturally belongs outside the class but needs access to private data.

A common example is operator overloading.

For example, outputting a custom class object:

```cpp
#include <iostream>

class Point
{
private:
    int m_x {};
    int m_y {};

public:
    Point(int x, int y)
        : m_x { x }, m_y { y }
    {
    }

    friend std::ostream& operator<<(
        std::ostream& out,
        const Point& point
    );
};

std::ostream& operator<<(
    std::ostream& out,
    const Point& point
)
{
    out << '(' << point.m_x << ", " << point.m_y << ')';
    return out;
}

int main()
{
    Point p { 10, 20 };

    std::cout << p << '\n';
}
```

The function is not a member of Point, but it can access `m_x` and `m_y`.

**Best practice:** Use friendship when it genuinely improves the design. Do not make everything a friend just to avoid designing a public interface.

---

# 15.9 Friend Classes and Friend Member Functions

Friendship can also be granted to an entire class or to a specific member function of another class.

## 1. Friend classes

A friend class can access the private and protected members of the class that grants friendship.

Example:

```cpp
#include <iostream>

class Player
{
private:
    int m_health { 100 };

    friend class GameManager;
};

class GameManager
{
public:
    void displayHealth(const Player& player)
    {
        std::cout << player.m_health << '\n';
    }
};

int main()
{
    Player player {};
    GameManager manager {};

    manager.displayHealth(player);
}
```

`GameManager` can access `Player::m_health` because Player declared it as a friend class.

## 2. Friend member functions

Instead of granting friendship to an entire class, we can grant access to only one member function.

Example:

```cpp
class Player;

class GameManager
{
public:
    void displayHealth(const Player& player);
};

class Player
{
private:
    int m_health { 100 };

    friend void GameManager::displayHealth(const Player& player);
};

void GameManager::displayHealth(const Player& player)
{
    std::cout << player.m_health << '\n';
}
```

Only `GameManager::displayHealth()` is a friend.

Other GameManager member functions do not automatically receive access.

## 3. Friendship is not mutual

If class A declares class B as a friend, that does not mean class A becomes a friend of B.

Friendship is not automatically reciprocal.

## 4. Friendship is not inherited

If a class is a friend of another class, its derived classes do not automatically receive that friendship.

## 5. Friendship is not transitive

If A is a friend of B, and B is a friend of C, A does not automatically become a friend of C.

**Remember:** Friendship is an explicit access permission. Grant only the access that is actually needed.

---

# 15.10 Ref Qualifiers

This is a more advanced C++ topic.

We already know that member functions can be marked `const`.

C++ also allows member functions to be restricted based on whether the object is an lvalue or an rvalue.

These are called ref-qualified member functions.

## 1. Quick revision: lvalues and rvalues

An lvalue is an expression that identifies an object with a persistent identity.

Example:

```cpp
int x { 10 };
```

`x` is an lvalue.

An rvalue is generally a temporary value or an expression that does not represent a persistent object in the same way.

Example:

```cpp
10
```

and:

```cpp
x + 5
```

are rvalues.

## 2. What are ref qualifiers?

We can restrict a member function to be called only on lvalues or only on rvalues.

Use:
- `&` for lvalue objects.
- `&&` for rvalue objects.

Example:

```cpp
#include <iostream>

class Player
{
public:
    void display() &
    {
        std::cout << "Called on an lvalue\n";
    }

    void display() &&
    {
        std::cout << "Called on an rvalue\n";
    }
};

int main()
{
    Player player {};

    player.display();

    Player {}.display();
}
```

Output:

```text
Called on an lvalue
Called on an rvalue
```

Why?

- `player` is a named object, so it is an lvalue.
- `Player {}` is a temporary object, so it is an rvalue.

## 3. Why are ref qualifiers useful?

They allow us to provide different behaviour depending on whether the current object is a persistent object or a temporary.

For example, we may want to return a reference to an internal member only when the object is an lvalue.

```cpp
#include <string>

class Player
{
private:
    std::string m_name { "Hero" };

public:
    const std::string& getName() const &
    {
        return m_name;
    }

    std::string getName() &&
    {
        return std::move(m_name);
    }
};
```

The first overload is intended for lvalue objects.

The second is intended for rvalue objects.

This avoids returning a reference to a member of a temporary object that is about to be destroyed.

Note: `std::move` is declared in `<utility>`.

## 4. Ref qualifiers and const

Ref qualifiers can be combined with const.

Examples:

```cpp
void function() &;
void function() const &;
void function() &&;
void function() const &&;
```

These distinguish:
- Non-const lvalue objects.
- Const lvalue objects.
- Non-const rvalue objects.
- Const rvalue objects.

## 5. Important rules

- `&` means the function can be called on lvalue objects.
- `&&` means the function can be called on rvalue objects.
- Ref-qualified overloads can have different implementations.
- Ref qualifiers help control object usage and lifetime-related behaviour.

**Best practice:** Understand lvalues and rvalues before using ref-qualified member functions extensively.

---

