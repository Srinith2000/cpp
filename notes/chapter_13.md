# Chapter 13 — Compound Types: Enums and Structs

---

## 13.1 Introduction to Program-Defined (User-Defined) Types

So far, we have used built-in types provided by C++:

```cpp
int age { 20 };
double price { 99.5 };
char grade { 'A' };
bool isAlive { true };
```

But what if we want to represent something more complex, such as a player in a game?

A player might have:
- Name
- Health
- Level
- Gold
- Attack power

Creating separate variables for every player would become difficult to manage.

C++ allows us to create our own types. These are called **program-defined types** or **user-defined types**.

Examples include:
- Enumerations (`enum`)
- Structures (`struct`)
- Classes (`class`)
- Unions (`union`)

Example:

```cpp
struct Player
{
    int health {};
    int level {};
    int gold {};
};
```

We have created a new type called `Player`.

We can now create variables of this type:

```cpp
Player player1 {};
Player player2 {};
```

Each player has its own independent members.

**Important:** Defining a type does not create an object. It only tells the compiler what that type looks like.

---

## 13.2 Unscoped Enumerations

### What is an enumeration?

An enumeration (`enum`) is a user-defined type that represents a set of named integral constants.

Suppose we are making a game with three character classes:

- Warrior
- Mage
- Archer

We could use integers:

```cpp
int characterClass { 0 };
```

But what does `0` represent?

We could use an enum instead:

```cpp
enum CharacterClass
{
    warrior,
    mage,
    archer
};
```

Now we can create an enum variable:

```cpp
CharacterClass playerClass { warrior };
```

This is much more readable.

### How do enum values work?

By default, enumerators receive integer values starting from `0`.

```cpp
enum CharacterClass
{
    warrior, // 0
    mage,    // 1
    archer   // 2
};
```

We can also assign values manually:

```cpp
enum CharacterClass
{
    warrior = 1,
    mage = 5,
    archer = 10
};
```

The next enumerator continues from the previous value if no value is specified.

```cpp
enum Level
{
    easy = 1,
    medium, // 2
    hard    // 3
};
```

### Using enums with switch

```cpp
#include <iostream>

enum CharacterClass
{
    warrior,
    mage,
    archer
};

int main()
{
    CharacterClass playerClass { mage };

    switch (playerClass)
    {
    case warrior:
        std::cout << "Warrior selected\n";
        break;

    case mage:
        std::cout << "Mage selected\n";
        break;

    case archer:
        std::cout << "Archer selected\n";
        break;
    }
}
```

### Why use enums?

- Makes code readable.
- Prevents arbitrary values from being used accidentally.
- Groups related constants together.
- Makes switch statements easier to understand.

### Important: Unscoped enum names

Unscoped enumerators are introduced into the surrounding scope.

```cpp
enum Color
{
    red,
    green,
    blue
};
```

We can use:

```cpp
Color selectedColor { red };
```

But if another enum also declares `red` in the same scope, a naming conflict can occur.

This is one reason scoped enums are often preferred.

---

## 13.3 Unscoped Enumerator Integral Conversions

Unscoped enums can implicitly convert to integral types.

Example:

```cpp
#include <iostream>

enum Color
{
    red,
    green,
    blue
};

int main()
{
    Color selectedColor { green };

    int value { selectedColor };

    std::cout << value << '\n'; // 1
}
```

Why is the output `1`?

Because:
- `red` = 0
- `green` = 1
- `blue` = 2

We can also explicitly convert integers into enums using `static_cast`.

```cpp
int value { 2 };

Color selectedColor { static_cast<Color>(value) };
```

**Warning:** Explicitly converting an arbitrary integer to an enum does not automatically make it a valid enumerator.

For example:

```cpp
Color selectedColor { static_cast<Color>(100) };
```

The resulting enum value may not correspond to any named enumerator.

Avoid assuming that every integer is a valid enum value.

### Specifying the underlying type

By default, the compiler chooses an integral underlying type for an enum.

We can specify one:

```cpp
enum Color : int
{
    red,
    green,
    blue
};
```

Other examples:

```cpp
enum Status : unsigned char
{
    inactive,
    active
};
```

This can be useful when the underlying representation matters.

---

## 13.4 Converting an Enumeration to and from a String

Enums are useful internally, but users generally prefer readable text.

Consider:

```cpp
enum CharacterClass
{
    warrior,
    mage,
    archer
};
```

If we print an enum directly, we get its integral value, not its name.

We can create a function that converts an enum to a string.

### Enum to string

```cpp
#include <iostream>
#include <string_view>

enum CharacterClass
{
    warrior,
    mage,
    archer
};

constexpr std::string_view getClassName(CharacterClass characterClass)
{
    switch (characterClass)
    {
    case warrior:
        return "Warrior";

    case mage:
        return "Mage";

    case archer:
        return "Archer";
    }

    return "Unknown";
}

int main()
{
    CharacterClass playerClass { mage };

    std::cout << getClassName(playerClass);
}
```

Output:

```text
Mage
```

Notice that we use `std::string_view` because we are returning views of string literals.

### String to enum

We can also convert user input into an enum.

```cpp
#include <iostream>
#include <string_view>

enum CharacterClass
{
    warrior,
    mage,
    archer
};

CharacterClass getClassFromInput(std::string_view input)
{
    if (input == "warrior")
        return warrior;

    if (input == "mage")
        return mage;

    if (input == "archer")
        return archer;

    return warrior; // Example fallback
}
```

In a real program, returning `warrior` for invalid input may be misleading. A better design is to report failure using `std::optional`.

```cpp
#include <optional>
#include <string_view>

std::optional<CharacterClass> getClassFromInput(std::string_view input)
{
    if (input == "warrior")
        return warrior;

    if (input == "mage")
        return mage;

    if (input == "archer")
        return archer;

    return std::nullopt;
}
```

Now the caller can check whether the conversion succeeded.

---

## 13.5 Introduction to Overloading the I/O Operators

C++ allows us to overload operators for our own types.

For example, we can customize how `std::cout` prints an object.

The insertion operator is:

```cpp
<<
```

The extraction operator is:

```cpp
>>
```

### Overloading operator<<

Consider:

```cpp
#include <iostream>

struct Point
{
    int x {};
    int y {};
};
```

We want to print a `Point` like this:

```text
(10, 20)
```

We can overload `operator<<`:

```cpp
#include <iostream>

struct Point
{
    int x {};
    int y {};
};

std::ostream& operator<<(std::ostream& out, const Point& point)
{
    out << '(' << point.x << ", " << point.y << ')';

    return out;
}

int main()
{
    Point p { 10, 20 };

    std::cout << p << '\n';
}
```

Output:

```text
(10, 20)
```

### Understanding the function

```cpp
std::ostream& operator<<(std::ostream& out, const Point& point)
```

- `std::ostream&`: Returns a reference to the output stream.
- `operator<<`: The operator being overloaded.
- `out`: The stream receiving the output.
- `point`: The object we want to print.

Why return `std::ostream&`?

So we can chain output operations:

```cpp
std::cout << p << " is a point\n";
```

### Overloading operator>>

We can also customize input.

```cpp
#include <iostream>

struct Point
{
    int x {};
    int y {};
};

std::istream& operator>>(std::istream& in, Point& point)
{
    in >> point.x >> point.y;

    return in;
}

int main()
{
    Point p {};

    std::cout << "Enter x and y: ";
    std::cin >> p;

    std::cout << p.x << ", " << p.y << '\n';
}
```

We pass the `Point` by non-const reference because input modifies its members.

**Remember:**
- `operator<<` usually receives the object by const reference.
- `operator>>` usually receives the object by non-const reference.
- Both return the stream by reference to support chaining.

---

## 13.6 Scoped Enumerations (Enum Classes)

Unscoped enums have a problem: their enumerator names are placed into the surrounding scope.

C++ provides scoped enumerations to solve this.

Syntax:

```cpp
enum class CharacterClass
{
    warrior,
    mage,
    archer
};
```

Now we must use the enum name to access its enumerators.

```cpp
CharacterClass playerClass { CharacterClass::mage };
```

### Advantages of enum class

**1. Prevents naming conflicts**

```cpp
enum class Color
{
    red,
    green,
    blue
};

enum class TrafficLight
{
    red,
    yellow,
    green
};
```

No naming conflict occurs because the enumerators belong to their respective enum scopes.

**2. No implicit conversion to integers**

```cpp
enum class Color
{
    red,
    green,
    blue
};

int main()
{
    Color selected { Color::green };

    // int value { selected }; // Error
}
```

If we really need the underlying integer:

```cpp
int value { static_cast<int>(selected) };
```

**3. Stronger type safety**

Different enum classes are distinct types.

```cpp
enum class Weapon
{
    sword,
    bow
};

enum class Armor
{
    helmet,
    shield
};

int main()
{
    Weapon weapon { Weapon::sword };

    // Armor armor { weapon }; // Error
}
```

### Specifying an underlying type

```cpp
enum class Status : unsigned char
{
    inactive,
    active
};
```

### Unscoped enum vs scoped enum

| Unscoped enum | Scoped enum |
|---|---|
| `enum Color` | `enum class Color` |
| Enumerators can be accessed directly | Use `Color::red` |
| Can implicitly convert to integers | No implicit integer conversion |
| More likely to cause naming conflicts | Better type safety |
| Older style | Generally preferred in modern C++ |

**Best practice:** Prefer `enum class` unless you have a specific reason to use an unscoped enum.

---

## 13.7 Introduction to Structs, Members, and Member Selection

An enum represents one value from a fixed set of choices.

A struct allows us to combine multiple related variables into one object.

Example:

```cpp
struct Player
{
    int health {};
    int level {};
    int gold {};
};
```

Here:
- `Player` is the struct type.
- `health`, `level`, and `gold` are data members.

### Creating struct objects

```cpp
Player player1 {};
Player player2 {};
```

Each object has its own data.

### Accessing members

We use the member selection operator:

```cpp
.
```

Example:

```cpp
Player player {};

player.health = 100;
player.level = 1;
player.gold = 50;
```

Printing:

```cpp
std::cout << player.health;
```

### Complete example

```cpp
#include <iostream>

struct Player
{
    int health {};
    int level {};
    int gold {};
};

int main()
{
    Player player {};

    player.health = 100;
    player.level = 1;
    player.gold = 50;

    std::cout << "Health: " << player.health << '\n';
    std::cout << "Level: " << player.level << '\n';
    std::cout << "Gold: " << player.gold << '\n';
}
```

### Why use structs?

Instead of managing separate variables:

```cpp
int playerHealth {};
int playerLevel {};
int playerGold {};
```

We can group them:

```cpp
Player player {};
```

This makes the program easier to organize and maintain.

---

## 13.8 Struct Aggregate Initialization

We can initialize all struct members when creating an object.

This is called **aggregate initialization**.

Example:

```cpp
struct Player
{
    int health {};
    int level {};
    int gold {};
};

int main()
{
    Player player { 100, 1, 50 };
}
```

The values are assigned in declaration order:

| Member | Value |
|---|---:|
| health | 100 |
| level | 1 |
| gold | 50 |

### Important: Order matters

```cpp
Player player { 100, 1, 50 };
```

This means:

```cpp
health = 100;
level = 1;
gold = 50;
```

If you change the order of members in the struct, the meaning of positional initialization changes.

### Partial initialization

You do not have to provide every value.

```cpp
Player player { 100 };
```

The remaining members are initialized using their default member initializers, or are value-initialized if no default member initializer exists.

### Designated initializers (C++20)

C++20 allows us to specify members by name.

```cpp
Player player {
    .health = 100,
    .level = 5,
    .gold = 200
};
```

This is easier to read when a struct has many members.

Important rules:
- Designated initializers require C++20.
- The designated members must appear in declaration order.
- C++ designated initializers use member names, not arbitrary positional reordering.

---

## 13.9 Default Member Initialization

We can provide default values directly inside the struct definition.

Example:

```cpp
struct Player
{
    int health { 100 };
    int level { 1 };
    int gold { 0 };
};
```

These are called **default member initializers**.

Now:

```cpp
Player player {};
```

Automatically initializes:

```text
health = 100
level  = 1
gold   = 0
```

### Overriding default values

```cpp
Player player { 50, 5, 100 };
```

The explicitly supplied values override the defaults.

Result:

```text
health = 50
level  = 5
gold   = 100
```

### Partial initialization with defaults

```cpp
Player player { 50 };
```

Result:

```text
health = 50
level  = 1
gold   = 0
```

### Why use default member initializers?

- Prevent uninitialized members.
- Provide sensible default values.
- Reduce repeated initialization code.
- Make struct objects safer to create.

**Best practice:** Give struct members sensible default initializers whenever possible.

---

## 13.10 Passing and Returning Structs

Structs can be passed to functions just like fundamental types.

### Pass by value

```cpp
struct Player
{
    int health {};
    int gold {};
};

void damagePlayer(Player player)
{
    player.health -= 10;
}
```

When we pass by value, a copy of the struct is created.

Changes inside the function do not affect the original object.

Example:

```cpp
Player player { 100, 50 };

damagePlayer(player);

// Original health is still 100
```

### Pass by reference

If we want to modify the original struct:

```cpp
void damagePlayer(Player& player)
{
    player.health -= 10;
}
```

Now the original player's health changes.

### Pass by const reference

If we only want to read the struct:

```cpp
void displayPlayer(const Player& player)
{
    std::cout << player.health << '\n';
    std::cout << player.gold << '\n';
}
```

This:
- Avoids copying the struct.
- Prevents accidental modification.
- Is especially useful for larger structs.

### Returning a struct

A function can return a struct by value.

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

Returning by value is normal and efficient in modern C++ because compilers can use copy elision.

### Summary

| Method | Effect |
|---|---|
| `Player player` | Creates a copy |
| `Player& player` | Can modify the original |
| `const Player& player` | Reads the original without modifying it |
| `Player` as return type | Returns a struct value |

---

## 13.11 Struct Miscellany

### 1. Structs can contain other structs

We can use one program-defined type as a member of another.

Example:

```cpp
struct Position
{
    int x {};
    int y {};
};

struct Player
{
    int health {};
    Position position {};
};
```

Now a player has a position.

```cpp
Player player {};

player.health = 100;
player.position.x = 10;
player.position.y = 20;
```

We can access nested members using multiple dots.

```cpp
std::cout << player.position.x;
```

### 2. Nested initialization

```cpp
Player player { 100, { 10, 20 } };
```

This initializes:
- Health = 100
- Position x = 10
- Position y = 20

### 3. Structs should generally own their data

A struct should usually store data that it owns.

For example:

```cpp
#include <string>

struct Player
{
    std::string name {};
    int health {};
};
```

`std::string` owns its character data.

Be careful when using `std::string_view`, pointers, or references as struct members. These can refer to data that gets destroyed or changed elsewhere.

Example of a potentially dangerous design:

```cpp
#include <string_view>

struct Player
{
    std::string_view name {};
};
```

If the original string is destroyed, `name` becomes a dangling view.

### 4. Struct padding

The compiler may insert unused bytes between members to satisfy alignment requirements.

This is called **padding**.

Example:

```cpp
struct Example
{
    char a {};
    int b {};
};
```

You might expect the size to be:

```text
1 + 4 = 5 bytes
```

But the actual size may be larger because of padding.

Use `sizeof` to inspect the actual size:

```cpp
std::cout << sizeof(Example);
```

The exact size depends on the implementation and alignment rules.

---

## 13.12 Member Selection with Pointers and References

We already know how to access a struct member using the dot operator.

```cpp
Player player {};

player.health = 100;
```

What happens when we have a pointer to a struct?

### Accessing members through pointers

```cpp
Player player {};

Player* ptr { &player };
```

We can access members using:

```cpp
(*ptr).health = 50;
```

Why the parentheses?

Because `.` has higher precedence than `*`.

Without parentheses:

```cpp
*ptr.health
```

The compiler tries to access `health` on `ptr` itself, which is not what we want.

### The arrow operator

C++ provides a shorter way:

```cpp
ptr->health = 50;
```

This is equivalent to:

```cpp
(*ptr).health = 50;
```

### Dot vs arrow

| Situation | Operator |
|---|---|
| Normal struct object | `.` |
| Reference to struct | `.` |
| Pointer to struct | `->` |

Example:

```cpp
Player player {};

Player& ref { player };
Player* ptr { &player };

player.health = 100;
ref.health = 90;
ptr->health = 80;
```

All three access the same original object.

---

## 13.13 Class Templates

A template allows us to write code that works with different data types.

We already know how to create a normal struct:

```cpp
struct Pair
{
    int first {};
    int second {};
};
```

But this only works with integers.

What if we want a pair of:
- Two doubles?
- Two strings?
- Two characters?

We could create separate structs, but that would repeat code.

Templates solve this problem.

### Creating a class template

```cpp
template <typename T>
struct Pair
{
    T first {};
    T second {};
};
```

Here:
- `template` declares a template.
- `typename T` introduces a template type parameter.
- `T` is a placeholder for a type.

### Creating objects

```cpp
Pair<int> numbers { 10, 20 };

Pair<double> prices { 10.5, 20.5 };
```

The compiler creates the appropriate version of the struct for each type.

### Multiple template parameters

We can use more than one type parameter.

```cpp
template <typename T, typename U>
struct Pair
{
    T first {};
    U second {};
};
```

Now:

```cpp
Pair<int, double> data { 10, 5.5 };
```

The first member is an integer, and the second is a double.

### Important

A class template is a blueprint for generating class types.

The actual type is created when we provide template arguments, such as:

```cpp
Pair<int>
```

---

## 13.14 Class Template Argument Deduction (CTAD) and Deduction Guides

Normally, we specify template arguments explicitly.

```cpp
Pair<int> numbers { 10, 20 };
```

C++17 introduced **Class Template Argument Deduction (CTAD)**.

CTAD allows the compiler to determine template arguments from the initializer when it has enough information.

Example:

```cpp
Pair numbers { 10, 20 };
```

The compiler deduces:

```cpp
Pair<int>
```

Another example:

```cpp
Pair values { 10, 5.5 };
```

For a two-parameter aggregate template, the compiler can deduce the member types:

```cpp
Pair<int, double>
```

Aggregate CTAD is supported starting in C++20.

### Deduction guides

Sometimes the compiler cannot determine the desired type automatically.

We can provide a deduction guide.

Example:

```cpp
template <typename T>
struct Box
{
    T value {};
};

Box(const char*) -> Box<std::string>;
```

Now we can write:

```cpp
#include <string>

Box box { "Hello" };
```

The deduction guide tells the compiler to deduce `Box<std::string>`.

### Why use CTAD?

- Reduces repetitive type declarations.
- Makes code shorter.
- Improves readability when types are obvious.

---

## 13.15 Alias Templates

We already know how to create type aliases using `using`.

Example:

```cpp
using Integer = int;
```

Now:

```cpp
Integer number { 10 };
```

This is equivalent to:

```cpp
int number { 10 };
```

But what if we want an alias for a template type?

We can create an **alias template**.

Example:

```cpp
#include <vector>

template <typename T>
using List = std::vector<T>;
```

Now we can write:

```cpp
List<int> numbers {};
List<double> prices {};
List<std::string> names {};
```

Instead of:

```cpp
std::vector<int> numbers {};
std::vector<double> prices {};
std::vector<std::string> names {};
```

### Normal alias vs alias template

Normal alias:

```cpp
using Integer = int;
```

Alias template:

```cpp
template <typename T>
using List = std::vector<T>;
```

The alias template can represent different types depending on the template argument.

### Why use alias templates?

- Reduce repeated complex type names.
- Improve readability.
- Make code easier to maintain.
- Provide convenient names for commonly used template types.

---

