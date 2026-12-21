# Chapter 14 — Introduction to Classes

---

# 14.1 Introduction to Object-Oriented Programming

Until now, most of our programs have followed a procedural programming approach.

## Procedural programming

Procedural programming focuses on:
- Writing functions.
- Passing data to functions.
- Performing operations on that data.
- Returning results.

Example:

```cpp
#include <iostream>

struct Player
{
    int health {};
    int gold {};
};

void takeDamage(Player& player, int damage)
{
    player.health -= damage;
}

void displayPlayer(const Player& player)
{
    std::cout << "Health: " << player.health << '\n';
    std::cout << "Gold: " << player.gold << '\n';
}

int main()
{
    Player player { 100, 50 };

    takeDamage(player, 20);
    displayPlayer(player);
}
```

Here, the data and the functions that operate on it are separate.

## Object-oriented programming (OOP)

Object-oriented programming focuses on creating objects that combine:

1. Data (properties).
2. Functions (behaviour).

For example, a player has:
- Health.
- Gold.
- Level.

A player can:
- Take damage.
- Heal.
- Collect gold.
- Level up.

Instead of keeping all the data and functions separate, we can place them together inside a class.

This is the foundation of object-oriented programming.

## What is a class?

A class is a program-defined compound type that bundles data and functions together.

Example:

```cpp
class Player
{
public:
    int health {};
    int gold {};

    void takeDamage(int damage)
    {
        health -= damage;
    }

    void display()
    {
        std::cout << "Health: " << health << '\n';
        std::cout << "Gold: " << gold << '\n';
    }
};
```

Creating an object:

```cpp
int main()
{
    Player player {};

    player.health = 100;
    player.gold = 50;

    player.takeDamage(20);
    player.display();
}
```

Here:
- `Player` is the class.
- `player` is an object (an instance of the class).
- `health` and `gold` are data members.
- `takeDamage()` and `display()` are member functions.

**Important:** A class is a blueprint. An object is an actual instance created from that blueprint.

---

# 14.2 Introduction to Classes

In the previous chapter, we learned about structs.

A struct can group related variables together.

However, structs have a weakness: they do not automatically protect their data.

## The class invariant problem

A class invariant is a condition that must remain true throughout an object's lifetime for that object to stay valid.

Consider a fraction:

```cpp
struct Fraction
{
    int numerator {};
    int denominator { 1 };
};
```

A valid fraction must satisfy:

```text
denominator != 0
```

But with a public struct, someone can write:

```cpp
Fraction fraction { 10, 0 };
```

This creates an invalid fraction.

The problem becomes worse when multiple members depend on each other.

Example:

```cpp
struct Employee
{
    std::string name {};
    char firstInitial {};
};
```

The intended invariant is:

```text
firstInitial must match the first character of name.
```

But someone could change `name` without updating `firstInitial`.

The object would become inconsistent.

## How classes help

Classes provide mechanisms to control access to their data and protect their invariants.

Example:

```cpp
class Fraction
{
private:
    int m_numerator {};
    int m_denominator { 1 };
};
```

The private members cannot be directly accessed from outside the class.

We can then provide public functions that validate changes.

This allows the class to control how its objects are created and modified.

## Class definition

```cpp
class Employee
{
private:
    int m_id {};
    int m_age {};
    double m_wage {};
};
```

Notice the keyword `class` instead of `struct`.

The main technical difference between a struct and a class is their default member access:

- Struct members are public by default.
- Class members are private by default.

We will explore access specifiers in lesson 14.5.

**Remember:** Structs and classes are technically very similar. We generally use structs for simple data aggregates and classes when we want to protect data and control behaviour.

---

# 14.3 Member Functions

A member function is a function that belongs to a class.

It operates on the data belonging to an object of that class.

Example:

```cpp
#include <iostream>

class Player
{
public:
    int health {};

    void takeDamage(int damage)
    {
        health -= damage;
    }
};

int main()
{
    Player player {};

    player.health = 100;
    player.takeDamage(20);

    std::cout << player.health;
}
```

Output:

```text
80
```

## How does a member function access data?

Notice:

```cpp
void takeDamage(int damage)
{
    health -= damage;
}
```

We did not pass a `Player` object as a parameter.

Why?

Because a member function has access to the members of the object it is called on.

For example:

```cpp
player.takeDamage(20);
```

The function operates on `player`.

## The implicit object

The object on which a member function is called is called the implicit object.

In:

```cpp
player.takeDamage(20);
```

`player` is the implicit object.

Inside the member function, we can access its members directly.

## Member functions can call other member functions

```cpp
class Player
{
public:
    int health { 100 };

    void takeDamage(int damage)
    {
        health -= damage;
        checkHealth();
    }

    void checkHealth()
    {
        if (health <= 0)
            std::cout << "Player defeated!\n";
    }
};
```

A member function can call another member function of the same class.

## Defining member functions outside the class

For larger classes, we often declare member functions inside the class and define them outside.

```cpp
#include <iostream>

class Player
{
public:
    int health { 100 };

    void takeDamage(int damage);
};

void Player::takeDamage(int damage)
{
    health -= damage;
}
```

The `::` operator is called the scope resolution operator.

It tells the compiler that `takeDamage()` belongs to `Player`.

Syntax:

```cpp
return_type ClassName::functionName(parameters)
{
    // Function body
}
```

This is useful when separating declarations and definitions into `.h` and `.cpp` files.

---

# 14.4 Const Class Objects and Const Member Functions

We already know that `const` prevents a variable from being modified.

The same idea applies to class objects.

Example:

```cpp
class Player
{
public:
    int health { 100 };

    void takeDamage(int damage)
    {
        health -= damage;
    }
};

int main()
{
    const Player player {};
}
```

The object `player` is const.

We cannot modify its members through this object.

```cpp
// player.health = 50; // Error
// player.takeDamage(10); // Error
```

Why is the second statement an error?

Because `takeDamage()` might modify the object.

## Const member functions

A const member function guarantees that it will not modify the object's state through the implicit object.

To declare one, add `const` after the parameter list.

```cpp
class Player
{
public:
    int health { 100 };

    void display() const
    {
        std::cout << health << '\n';
    }
};
```

Now we can call it on a const object.

```cpp
int main()
{
    const Player player {};

    player.display(); // Valid
}
```

## Non-const vs const member functions

```cpp
class Player
{
public:
    int health { 100 };

    void takeDamage(int damage)
    {
        health -= damage;
    }

    void display() const
    {
        std::cout << health;
    }
};
```

| Function | Can modify object state? | Can be called on const object? |
|---|---|---|
| `takeDamage()` | Yes | No |
| `display() const` | No | Yes |

## Important rule

A const member function cannot directly modify ordinary non-mutable data members.

It also cannot call non-const member functions on the same implicit object.

**Best practice:** If a member function does not need to modify the object, make it `const`.

---

# 14.5 Public and Private Members and Access Specifiers

Access specifiers control who can access the members of a class.

C++ provides three access specifiers:

1. `public`
2. `private`
3. `protected`

This chapter focuses on public and private.

## 1. Public

Public members can be accessed from outside the class.

```cpp
class Player
{
public:
    int health { 100 };
};
```

Usage:

```cpp
Player player {};

player.health = 50;
```

This is allowed.

## 2. Private

Private members can only be accessed by member functions and friends of the class.

```cpp
class Player
{
private:
    int health { 100 };
};
```

Usage:

```cpp
Player player {};

// player.health = 50; // Error
```

We cannot directly access `health`.

## 3. Default access

The default access level depends on whether we use `class` or `struct`.

```cpp
class Example
{
    int value {}; // Private by default
};
```

```cpp
struct Example
{
    int value {}; // Public by default
};
```

## Why use private members?

Suppose we have:

```cpp
class Player
{
public:
    int health { 100 };
};
```

Anyone can write:

```cpp
player.health = -5000;
```

This may violate the rules of our game.

Instead:

```cpp
class Player
{
private:
    int m_health { 100 };

public:
    void takeDamage(int damage)
    {
        if (damage > 0)
        {
            m_health -= damage;
        }

        if (m_health < 0)
            m_health = 0;
    }
};
```

Now outside code cannot directly change `m_health`.

The class controls how health changes.

## Naming convention: m_

You will often see member variables written like:

```cpp
int m_health {};
int m_gold {};
int m_level {};
```

The `m_` prefix means member variable.

It helps distinguish member variables from local variables and function parameters.

Example:

```cpp
class Player
{
private:
    int m_health { 100 };

public:
    void setHealth(int health)
    {
        m_health = health;
    }
};
```

Here:
- `m_health` is the member variable.
- `health` is the function parameter.

## Best practice

- Keep data members private.
- Make the public interface easy to understand.
- Put public members first and private implementation details afterward.

---

# 14.6 Access Functions

Since private members cannot be accessed directly, we sometimes provide public functions to retrieve or modify them.

These are called access functions.

There are two common types:

1. Getters (accessors).
2. Setters (mutators).

## Getters

A getter returns the value of a private member.

```cpp
class Player
{
private:
    int m_health { 100 };

public:
    int getHealth() const
    {
        return m_health;
    }
};
```

Usage:

```cpp
Player player {};

std::cout << player.getHealth();
```

## Setters

A setter changes the value of a private member.

```cpp
class Player
{
private:
    int m_health { 100 };

public:
    void setHealth(int health)
    {
        if (health >= 0 && health <= 100)
            m_health = health;
    }
};
```

Usage:

```cpp
Player player {};

player.setHealth(75);
```

Invalid values are rejected.

## Why are setters useful?

Without a setter, someone might try to assign an invalid value.

A setter allows us to validate the input before changing the object.

## Getters should generally be const

A getter should not modify the object.

Therefore:

```cpp
int getHealth() const
```

is preferred over:

```cpp
int getHealth()
```

## Important design point

Not every private member needs a getter and setter.

If you provide unrestricted getters and setters for everything, you may lose many of the benefits of encapsulation.

Only provide the operations that make sense for your class.

---

# 14.7 Member Functions Returning References to Data Members

A member function can return a reference to a private data member.

Example:

```cpp
class Player
{
private:
    int m_health { 100 };

public:
    int& getHealth()
    {
        return m_health;
    }
};
```

Usage:

```cpp
Player player {};

player.getHealth() = 50;
```

This modifies the original member.

Why?

Because the function returns an `int&`, not an `int` copy.

## Returning a const reference

We can also return a const reference.

```cpp
class Player
{
private:
    std::string m_name { "Hero" };

public:
    const std::string& getName() const
    {
        return m_name;
    }
};
```

This:
- Avoids copying the string.
- Prevents the caller from modifying it through the returned reference.

## Danger of returning references

A reference to a member is only valid while the object containing that member remains alive.

Example:

```cpp
const std::string& name = player.getName();
```

This is valid while `player` remains alive.

But returning a reference to a member of a temporary object can create a dangling reference.

**Best practice:** Only return references when the lifetime of the referenced object is clear and safe.

Also, do not expose mutable references to private members unless there is a strong reason. Doing so can bypass the validation that encapsulation is supposed to provide.

---

# 14.8 The Benefits of Data Hiding (Encapsulation)

Data hiding means hiding the internal implementation of a class from users.

The user interacts with the class through its public interface.

This is closely related to encapsulation.

## Without data hiding

```cpp
class Fraction
{
public:
    int m_numerator {};
    int m_denominator {};
};
```

Someone can create:

```cpp
Fraction fraction { 10, 0 };
```

This is invalid because the denominator is zero.

## With data hiding

```cpp
class Fraction
{
private:
    int m_numerator {};
    int m_denominator { 1 };

public:
    void setNumerator(int numerator)
    {
        m_numerator = numerator;
    }

    bool setDenominator(int denominator)
    {
        if (denominator == 0)
            return false;

        m_denominator = denominator;
        return true;
    }
};
```

Now the class controls how its data is changed.

## Interface vs implementation

### Interface

The interface describes how users interact with a class.

For example:

```cpp
fraction.setNumerator(10);
fraction.setDenominator(5);
```

### Implementation

The implementation is the internal code that makes the class work.

For example:

```cpp
bool setDenominator(int denominator)
{
    if (denominator == 0)
        return false;

    m_denominator = denominator;
    return true;
}
```

The user does not need to know how the validation works.

## Why is encapsulation important?

1. Prevents invalid object states.
2. Reduces accidental modification.
3. Makes large programs easier to maintain.
4. Allows internal implementation to change without changing how users interact with the class.
5. Makes responsibilities clearer.

**Remember:** A good class should protect its own data and provide a clear interface.

---

# 14.9 Introduction to Constructors

A constructor is a special member function used to initialize an object when it is created.

Consider:

```cpp
class Player
{
private:
    int m_health {};

public:
    void setHealth(int health)
    {
        m_health = health;
    }
};
```

We currently need two steps:

```cpp
Player player {};
player.setHealth(100);
```

A constructor allows us to initialize the object directly.

## Constructor syntax

A constructor:
- Has the same name as the class.
- Has no return type.
- Is called automatically when an object is created.

Example:

```cpp
class Player
{
private:
    int m_health {};

public:
    Player()
    {
        m_health = 100;
    }
};
```

Usage:

```cpp
Player player {};
```

The constructor runs automatically.

## Constructor with parameters

We can pass values into a constructor.

```cpp
class Player
{
private:
    int m_health {};
    int m_gold {};

public:
    Player(int health, int gold)
    {
        m_health = health;
        m_gold = gold;
    }
};
```

Usage:

```cpp
Player player { 100, 50 };
```

Now the player starts with 100 health and 50 gold.

## Constructors vs ordinary functions

| Constructor | Ordinary function |
|---|---|
| Same name as class | Any valid function name |
| No return type | Has a return type |
| Called during object initialization | Called explicitly |
| Initializes an object | Performs an operation |

## Important

If a class has user-declared constructors, it is no longer an aggregate.

That means the aggregate initialization rules from Chapter 13 no longer apply to it.

The constructor must match the arguments used to create the object.

---

# 14.10 Constructor Member Initializer Lists

In the previous lesson, we initialized members inside the constructor body.

Example:

```cpp
class Player
{
private:
    int m_health {};
    int m_gold {};

public:
    Player(int health, int gold)
    {
        m_health = health;
        m_gold = gold;
    }
};
```

This works, but there is a better way.

Use a member initializer list.

## Syntax

```cpp
ClassName(parameters)
    : member1(value1), member2(value2)
{
    // Constructor body
}
```

Example:

```cpp
class Player
{
private:
    int m_health {};
    int m_gold {};

public:
    Player(int health, int gold)
        : m_health { health }, m_gold { gold }
    {
    }
};
```

Usage:

```cpp
Player player { 100, 50 };
```

## Why use member initializer lists?

Member initializer lists initialize members directly.

By contrast, assigning inside the constructor body first initializes the members and then assigns new values.

This distinction matters especially for:
- Class-type members.
- Const members.
- Reference members.
- Members that do not have default constructors.

## Initialization order

Members are initialized in the order they are declared in the class, not the order written in the initializer list.

Example:

```cpp
class Example
{
private:
    int m_first {};
    int m_second {};

public:
    Example()
        : m_second { 20 }, m_first { 10 }
    {
    }
};
```

Although `m_second` appears first in the initializer list, `m_first` is initialized first because it is declared first.

**Best practice:** Write member initializers in the same order as the member declarations.

---

# 14.11 Default Constructors and Default Arguments

A default constructor is a constructor that can be called without arguments.

Example:

```cpp
class Player
{
public:
    Player()
    {
        std::cout << "Player created!\n";
    }
};
```

Usage:

```cpp
Player player {};
```

The default constructor is called.

## Implicit default constructor

If we do not declare any constructors, the compiler may generate a default constructor automatically.

Example:

```cpp
class Player
{
private:
    int m_health {};
};
```

We can write:

```cpp
Player player {};
```

The compiler provides an implicit default constructor.

However, once we declare our own constructor, the compiler does not automatically generate the implicit default constructor.

Example:

```cpp
class Player
{
public:
    Player(int health)
    {
    }
};

int main()
{
    // Player player {}; // Error
}
```

Why?

Because we declared a constructor that requires an argument, and no default constructor is available.

We can explicitly add one:

```cpp
class Player
{
public:
    Player() = default;

    Player(int health)
    {
    }
};
```

## Default arguments

We can also provide default parameter values.

```cpp
class Player
{
private:
    int m_health {};
    int m_gold {};

public:
    Player(int health = 100, int gold = 50)
        : m_health { health }, m_gold { gold }
    {
    }
};
```

Now all of these are valid:

```cpp
Player p1 {};
Player p2 { 80 };
Player p3 { 80, 200 };
```

Their initial values are:

| Object | Health | Gold |
|---|---:|---:|
| p1 | 100 | 50 |
| p2 | 80 | 50 |
| p3 | 80 | 200 |

A constructor with all parameters defaulted can act as a default constructor.

---

# 14.12 Delegating Constructors

Sometimes multiple constructors need to perform the same initialization.

Instead of repeating the same code, one constructor can call another constructor of the same class.

This is called constructor delegation.

Example:

```cpp
class Player
{
private:
    int m_health {};
    int m_gold {};

public:
    Player(int health, int gold)
        : m_health { health }, m_gold { gold }
    {
    }

    Player()
        : Player { 100, 50 }
    {
    }
};
```

Here:

```cpp
Player()
    : Player { 100, 50 }
{
}
```

delegates to the two-parameter constructor.

## Another example

```cpp
class Player
{
private:
    int m_health {};
    int m_gold {};

public:
    Player(int health, int gold)
        : m_health { health }, m_gold { gold }
    {
    }

    Player(int health)
        : Player { health, 50 }
    {
    }

    Player()
        : Player { 100, 50 }
    {
    }
};
```

Now all constructors reuse the same initialization logic.

## Important rule

A delegating constructor cannot initialize members separately in its member initializer list.

It must delegate to another constructor of the same class.

**Best practice:** Use constructor delegation to avoid repeating initialization logic.

---

# 14.13 Temporary Class Objects

A temporary object is an unnamed object that usually exists for a short period.

Example:

```cpp
Player player { 100, 50 };
```

Here, `player` is a named object.

But:

```cpp
Player { 100, 50 };
```

creates a temporary object.

## Temporary object as a function argument

```cpp
void displayPlayer(const Player& player)
{
    std::cout << player.getHealth();
}
```

We can call:

```cpp
displayPlayer(Player { 100, 50 });
```

A temporary Player object is created and passed to the function.

It remains alive for the duration of the full expression containing the call.

## Temporary objects and return values

```cpp
Player createPlayer()
{
    return Player { 100, 50 };
}
```

The function returns a Player object.

We can write:

```cpp
Player player { createPlayer() };
```

Modern C++ compilers can often construct the returned object directly in its final destination.

## Why are temporary objects useful?

- Avoid unnecessary named variables.
- Pass objects directly to functions.
- Return objects conveniently.
- Make expressions shorter.

---

# 14.14 Introduction to the Copy Constructor

A copy constructor initializes a new object using an existing object of the same class.

Example:

```cpp
class Player
{
public:
    int health {};

    Player(int h)
        : health { h }
    {
    }

    Player(const Player& other)
        : health { other.health }
    {
    }
};
```

The copy constructor is:

```cpp
Player(const Player& other)
```

It receives another Player object by const reference.

## Using the copy constructor

```cpp
Player player1 { 100 };

Player player2 { player1 };
```

Here, `player2` is initialized using `player1`.

The copy constructor runs.

## What if we do not write a copy constructor?

The compiler can generate an implicit copy constructor.

Example:

```cpp
class Player
{
public:
    int health {};
};
```

Usage:

```cpp
Player player1 {};
player1.health = 100;

Player player2 { player1 };
```

The compiler-generated copy constructor performs memberwise copying.

In this example, the value of `health` is copied.

## Memberwise copying

Memberwise copying means each member of the original object is copied into the corresponding member of the new object.

Example:

```cpp
class Player
{
public:
    int health {};
    int gold {};
};
```

When copying a Player:
- `health` is copied.
- `gold` is copied.

For members such as `std::string`, the string object is copied according to its copy semantics.

**Important:** A compiler-generated copy constructor does not automatically perform a deep copy of memory owned through raw pointers.

---

# 14.15 Class Initialization and Copy Elision

When creating objects, C++ provides several initialization forms.

Example:

```cpp
Player player1 {};
Player player2 { player1 };
Player player3 = player1;
```

The second and third forms initialize an object from another object.

## Copy initialization

```cpp
Player player2 = player1;
```

This is copy initialization.

It initializes `player2` using `player1`.

## Direct initialization

```cpp
Player player2 { player1 };
```

This is direct-list initialization.

It can also invoke the copy constructor.

## Copy elision

Copy elision is when the compiler omits certain copy or move operations while preserving the program's required behaviour.

Example:

```cpp
Player createPlayer()
{
    return Player { 100, 50 };
}

int main()
{
    Player player { createPlayer() };
}
```

Modern C++ can construct the returned object directly in the destination.

In guaranteed copy-elision cases, no intermediate copy object is created.

## Why is copy elision useful?

- Avoids unnecessary copying.
- Improves performance.
- Makes returning objects by value efficient.
- Simplifies code.

## The as-if rule

The as-if rule allows the compiler to optimize a program as long as the observable behaviour remains the same.

Copy elision is a special case with additional language rules.

---

# 14.16 Converting Constructors and the Explicit Keyword

A converting constructor is a constructor that allows a value of another type to be converted into an object of the class.

Consider:

```cpp
class Distance
{
private:
    double m_kilometers {};

public:
    Distance(double km)
        : m_kilometers { km }
    {
    }
};
```

We can write:

```cpp
Distance distance { 5.0 };
```

But because the constructor accepts one argument and is not explicit, C++ can also use it for implicit conversions.

Example:

```cpp
Distance distance = 5.0;
```

The `double` is implicitly converted into a `Distance`.

## The problem with implicit conversions

Implicit conversions can sometimes allow unintended code.

Example:

```cpp
class Fraction
{
public:
    Fraction(int numerator, int denominator = 1)
    {
    }
};
```

A function expecting a Fraction might accept an integer through implicit conversion.

This may be undesirable.

## Using explicit

We can prevent implicit conversions by marking the constructor `explicit`.

```cpp
class Distance
{
private:
    double m_kilometers {};

public:
    explicit Distance(double km)
        : m_kilometers { km }
    {
    }
};
```

Now:

```cpp
Distance distance { 5.0 }; // Valid

// Distance distance2 = 5.0; // Error
```

Direct initialization is still allowed.

Copy initialization using an implicit conversion is rejected.

## When should we use explicit?

A useful rule:

**Make constructors that accept a single argument explicit by default.**

Only allow implicit conversion when it is intentional, safe, and makes sense.

Do not make copy constructors or move constructors explicit.

---

# 14.17 Constexpr Aggregates and Classes

We already learned about `constexpr` functions and variables.

C++ also allows classes to participate in compile-time evaluation.

## Constexpr objects

A class object can be declared `constexpr` if its type and initialization satisfy constant-expression requirements.

Example:

```cpp
struct Point
{
    int x {};
    int y {};
};

int main()
{
    constexpr Point point { 10, 20 };
}
```

This works because `Point` is a suitable literal type and the values are known at compile time.

## Constexpr constructors

A constructor can be declared `constexpr`.

Example:

```cpp
class Point
{
private:
    int m_x {};
    int m_y {};

public:
    constexpr Point(int x, int y)
        : m_x { x }, m_y { y }
    {
    }

    constexpr int getX() const
    {
        return m_x;
    }

    constexpr int getY() const
    {
        return m_y;
    }
};
```

Now:

```cpp
constexpr Point point { 10, 20 };

static_assert(point.getX() == 10);
static_assert(point.getY() == 20);
```

`static_assert` checks a condition during compilation.

If the condition is false, compilation fails.

## Constexpr member functions

A member function can also be constexpr.

```cpp
constexpr int getX() const
{
    return m_x;
}
```

This allows the function to be evaluated at compile time when used in a suitable constant-expression context.

## Important

A constexpr member function is not automatically const in modern C++.

If it does not modify the object, write both:

```cpp
constexpr int getX() const
```

Here:
- `constexpr` allows compile-time evaluation.
- `const` promises not to modify the object.

---

