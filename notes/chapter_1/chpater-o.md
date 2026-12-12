

# Chapter O — Bit Manipulation (Optional)

---

## Introduction: What is Bit Manipulation?

Computers store information using binary digits called **bits**.

A bit can have only two possible values:

- `0` — OFF
- `1` — ON

A group of 8 bits is called a byte.

Example:

```text
0000 0101
```

This is an 8-bit binary number.

Bit manipulation means directly working with individual bits instead of treating a variable as one complete number.

It is useful in:
- Operating systems
- Embedded systems
- Graphics programming
- GPU programming
- Encryption
- Compression
- Memory optimization
- Hardware-level programming

---

# O.1 — Bit Flags and Bit Manipulation via std::bitset

## 1. What are bit flags?

Normally, we use Boolean variables to store true or false values.

```cpp
bool isHungry { true };
bool isHappy { false };
bool isSleeping { true };
```

Each Boolean represents one condition.

But imagine storing 8 different conditions. Instead of using 8 separate variables, we can store 8 flags inside a single 8-bit value.

Example:

```text
Bit position:  7 6 5 4 3 2 1 0
               0 0 0 0 1 0 1 0
```

Here:
- Bit 1 is ON.
- Bit 3 is ON.
- All other bits are OFF.

Each individual bit represents a Boolean condition.

These are called **bit flags**.

## 2. Bit positions

Bit positions are counted from right to left, starting at 0.

```text
Bit position:  7 6 5 4 3 2 1 0
Binary:        0 0 0 0 0 1 0 1
```

In this example:
- Position 0 = 1
- Position 2 = 1
- Other positions = 0

Remember: Bit positions start at zero, not one.

## 3. Introduction to std::bitset

C++ provides `std::bitset` to work with a fixed number of bits.

Include:

```cpp
#include <bitset>
```

Example:

```cpp
#include <iostream>
#include <bitset>

int main()
{
    std::bitset<8> bits { 0b00000101 };

    std::cout << bits << '\n';

    return 0;
}
```

Output:

```text
00000101
```

`std::bitset<8>` creates a bitset containing exactly 8 bits.

## 4. Important std::bitset functions

There are four important functions:

| Function | Purpose |
|---|---|
| `test(position)` | Check whether a bit is ON |
| `set(position)` | Turn a bit ON |
| `reset(position)` | Turn a bit OFF |
| `flip(position)` | Reverse a bit |

### A. set()

Turns a bit ON.

```cpp
std::bitset<8> bits { 0b00000101 };

bits.set(1);

std::cout << bits;
```

Before:

```text
00000101
```

After:

```text
00000111
```

Bit position 1 changed from 0 to 1.

### B. reset()

Turns a bit OFF.

```cpp
std::bitset<8> bits { 0b00000101 };

bits.reset(2);

std::cout << bits;
```

Before:

```text
00000101
```

After:

```text
00000001
```

### C. flip()

Reverses a bit.

- 0 becomes 1.
- 1 becomes 0.

```cpp
std::bitset<8> bits { 0b00000101 };

bits.flip(0);

std::cout << bits;
```

Output:

```text
00000100
```

### D. test()

Checks whether a bit is ON or OFF.

```cpp
std::bitset<8> bits { 0b00000101 };

std::cout << bits.test(0) << '\n';
std::cout << bits.test(1) << '\n';
```

Output:

```text
1
0
```

## 5. Complete example

```cpp
#include <iostream>
#include <bitset>

int main()
{
    std::bitset<8> player { 0b00000101 };

    player.set(3);
    player.flip(0);
    player.reset(2);

    std::cout << "Player flags: " << player << '\n';

    std::cout << "Bit 3: " << player.test(3) << '\n';
    std::cout << "Bit 2: " << player.test(2) << '\n';

    return 0;
}
```

## 6. Naming bit positions

Instead of remembering which position represents which condition, use named constants.

```cpp
#include <iostream>
#include <bitset>

int main()
{
    constexpr int isHungry { 0 };
    constexpr int isSad { 1 };
    constexpr int isHappy { 2 };
    constexpr int isSleeping { 3 };

    std::bitset<8> player {};

    player.set(isHappy);
    player.set(isSleeping);

    std::cout << player << '\n';

    std::cout << "Happy: " << player.test(isHappy) << '\n';
    std::cout << "Sleeping: " << player.test(isSleeping) << '\n';

    return 0;
}
```

This is much easier to understand than remembering raw bit positions.

---

# O.2 — Bitwise Operators

Bitwise operators perform operations on individual bits.

C++ provides six main bitwise operators.

| Operator | Name | Purpose |
|---|---|---|
| `&` | Bitwise AND | Both bits must be 1 |
| `|` | Bitwise OR | At least one bit must be 1 |
| `^` | Bitwise XOR | Bits must be different |
| `~` | Bitwise NOT | Flips every bit |
| `<<` | Left shift | Moves bits left |
| `>>` | Right shift | Moves bits right |

For these examples, we will use 4-bit binary numbers to make calculations easier.

## 1. Bitwise AND (`&`)

AND produces 1 only when both corresponding bits are 1.

Truth table:

| A | B | A & B |
|---|---|---|
| 0 | 0 | 0 |
| 0 | 1 | 0 |
| 1 | 0 | 0 |
| 1 | 1 | 1 |

Example:

```text
  0101
& 0011
------
  0001
```

C++:

```cpp
#include <iostream>
#include <bitset>

int main()
{
    std::bitset<4> a { 0b0101 };
    std::bitset<4> b { 0b0011 };

    std::cout << (a & b);

    return 0;
}
```

Output:

```text
0001
```

## 2. Bitwise OR (`|`)

OR produces 1 when at least one corresponding bit is 1.

Truth table:

| A | B | A \| B |
|---|---|---|
| 0 | 0 | 0 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | 1 |

Example:

```text
  0101
| 0011
------
  0111
```

C++:

```cpp
std::bitset<4> a { 0b0101 };
std::bitset<4> b { 0b0011 };

std::cout << (a | b);
```

Output:

```text
0111
```

## 3. Bitwise XOR (`^`)

XOR produces 1 when the corresponding bits are different.

Truth table:

| A | B | A ^ B |
|---|---|---|
| 0 | 0 | 0 |
| 0 | 1 | 1 |
| 1 | 0 | 1 |
| 1 | 1 | 0 |

Example:

```text
  0101
^ 0011
------
  0110
```

C++:

```cpp
std::bitset<4> a { 0b0101 };
std::bitset<4> b { 0b0011 };

std::cout << (a ^ b);
```

Output:

```text
0110
```

XOR is useful for toggling bits.

## 4. Bitwise NOT (`~`)

NOT reverses every bit.

Example with a 4-bit bitset:

```text
Original: 0101
NOT:      1010
```

C++:

```cpp
std::bitset<4> bits { 0b0101 };

std::cout << (~bits);
```

Output:

```text
1010
```

Important: The number of bits matters. Flipping 4 bits is different from flipping 8 bits.

## 5. Left shift (`<<`)

Left shift moves bits towards the left.

New bits entering from the right are zero.

Example:

```text
Original: 0011

0011 << 1 = 0110
0011 << 2 = 1100
```

C++:

```cpp
std::bitset<4> bits { 0b0011 };

std::cout << (bits << 1) << '\n';
std::cout << (bits << 2) << '\n';
```

Output:

```text
0110
1100
```

For unsigned integer values, shifting left by one position corresponds to multiplying by 2, provided the result fits in the type.

For example:

```cpp
unsigned int x { 5 };

std::cout << (x << 1); // 10
```

## 6. Right shift (`>>`)

Right shift moves bits towards the right.

New bits entering from the left are zero for `std::bitset`.

Example:

```text
Original: 1100

1100 >> 1 = 0110
1100 >> 2 = 0011
```

C++:

```cpp
std::bitset<4> bits { 0b1100 };

std::cout << (bits >> 1) << '\n';
std::cout << (bits >> 2) << '\n';
```

Output:

```text
0110
0011
```

For unsigned integer values, shifting right by one position corresponds to integer division by 2.

## 7. Important distinction: `<<` and `>>`

You have already seen these operators in input and output:

```cpp
std::cout << "Hello";
std::cin >> number;
```

They also perform bit shifting when used with integer operands.

The compiler determines which operation to perform based on the types of the operands.

When printing a shifted value, use parentheses:

```cpp
std::cout << (number << 1);
```

Otherwise, the expression may be interpreted as stream output rather than the shift operation you intended.

## 8. Assignment versions

Like arithmetic operators, bitwise operators have assignment versions.

| Operator | Equivalent |
|---|---|
| `&=` | `x = x & y` |
| `|=` | `x = x | y` |
| `^=` | `x = x ^ y` |
| `<<=` | `x = x << y` |
| `>>=` | `x = x >> y` |

Example:

```cpp
unsigned int x { 5 };

x <<= 1; // x = 10
x >>= 1; // x = 5
```

**Important:** Prefer unsigned integer types or `std::bitset` for bit manipulation. Avoid signed operands because their bitwise behavior can have additional complications.

---

# O.3 — Bit Manipulation with Bitwise Operators and Bit Masks

This is one of the most important lessons in this chapter.

## 1. What is a bit mask?

A bit mask is a predefined binary pattern used to select particular bits.

Think of a mask as a filter.

Suppose you have:

```text
Flags:  1010 0101
Mask:   0000 0100
```

The mask selects only bit position 2.

Bit masks allow us to:
- Check whether a bit is ON.
- Turn a bit ON.
- Turn a bit OFF.
- Toggle a bit.

## 2. Creating bit masks

We can define masks using binary literals.

```cpp
#include <cstdint>

constexpr std::uint8_t mask0 { 0b0000'0001 };
constexpr std::uint8_t mask1 { 0b0000'0010 };
constexpr std::uint8_t mask2 { 0b0000'0100 };
constexpr std::uint8_t mask3 { 0b0000'1000 };
```

A more convenient way is using left shift:

```cpp
constexpr std::uint8_t mask0 { 1u << 0 };
constexpr std::uint8_t mask1 { 1u << 1 };
constexpr std::uint8_t mask2 { 1u << 2 };
constexpr std::uint8_t mask3 { 1u << 3 };
```

Why does this work?

```text
1       = 0001
1 << 1  = 0010
1 << 2  = 0100
1 << 3  = 1000
```

Each shift moves the single ON bit to a different position.

## 3. Checking whether a bit is ON

Use bitwise AND (`&`).

Example:

```text
Flags: 0000 0101
Mask:  0000 0001
----------------
Result:0000 0001
```

Since the result is nonzero, bit 0 is ON.

C++:

```cpp
#include <iostream>
#include <cstdint>

int main()
{
    constexpr std::uint8_t mask0 { 1u << 0 };
    constexpr std::uint8_t mask1 { 1u << 1 };

    std::uint8_t flags { 0b0000'0101 };

    if (flags & mask0)
    {
        std::cout << "Bit 0 is ON\n";
    }

    if (flags & mask1)
    {
        std::cout << "Bit 1 is ON\n";
    }

    return 0;
}
```

Output:

```text
Bit 0 is ON
```

Why?

- Bit 0 is set in `flags`.
- Bit 1 is not set in `flags`.

## 4. Setting a bit (turning it ON)

Use bitwise OR assignment (`|=`).

Example:

```text
Flags: 0000 0101
Mask:  0000 0010
----------------
Result:0000 0111
```

C++:

```cpp
flags |= (1u << 1);
```

This turns bit 1 ON without changing the other bits.

## 5. Clearing a bit (turning it OFF)

Use bitwise AND with bitwise NOT.

```cpp
flags &= ~(1u << 2);
```

Let's understand:

```text
Mask:       0000 0100
NOT Mask:   1111 1011
```

Now perform AND:

```text
Flags:      0000 0101
NOT Mask:   1111 1011
---------------------
Result:     0000 0001
```

The selected bit becomes zero while the other bits remain unchanged.

For small unsigned integer types such as `std::uint8_t`, integer promotions occur during bitwise operations. If a compiler warns about signed conversion, explicitly cast the result back to the intended unsigned type:

```cpp
flags &= static_cast<std::uint8_t>(~(1u << 2));
```

## 6. Toggling a bit

Toggling means reversing the bit.

- If it is 0, make it 1.
- If it is 1, make it 0.

Use XOR (`^=`).

```cpp
flags ^= (1u << 2);
```

Example:

```text
Original: 0000 0101
Mask:     0000 0100
-------------------
Result:   0000 0001
```

Run the same operation again:

```text
Original: 0000 0001
Mask:     0000 0100
-------------------
Result:   0000 0101
```

The bit toggles every time.

## 7. Summary of bit manipulation

| Operation | Operator | Example |
|---|---|---|
| Check bit | `&` | `flags & mask` |
| Set bit | `\|=` | `flags \|= mask` |
| Clear bit | `& ~` | `flags &= ~mask` |
| Toggle bit | `^=` | `flags ^= mask` |

## 8. Real-world example: Game player states

Imagine a game where a player can have different states:

- Hungry
- Sad
- Angry
- Happy
- Laughing
- Sleeping
- Dead
- Crying

Instead of storing eight separate Boolean values, we can store these states in one byte.

```cpp
#include <iostream>
#include <cstdint>

int main()
{
    constexpr std::uint8_t isHungry   { 1u << 0 };
    constexpr std::uint8_t isSad      { 1u << 1 };
    constexpr std::uint8_t isAngry    { 1u << 2 };
    constexpr std::uint8_t isHappy    { 1u << 3 };
    constexpr std::uint8_t isLaughing { 1u << 4 };
    constexpr std::uint8_t isSleeping { 1u << 5 };
    constexpr std::uint8_t isDead     { 1u << 6 };
    constexpr std::uint8_t isCrying   { 1u << 7 };

    std::uint8_t player {};

    // Player becomes happy and starts laughing.
    player |= (isHappy | isLaughing);

    // Player stops laughing.
    player &= static_cast<std::uint8_t>(~isLaughing);

    std::cout << std::boolalpha;

    std::cout << "Happy: "
              << static_cast<bool>(player & isHappy) << '\n';

    std::cout << "Laughing: "
              << static_cast<bool>(player & isLaughing) << '\n';

    return 0;
}
```

Output:

```text
Happy: true
Laughing: false
```

This is a practical use of bit flags.

---

# O.4 — Converting Integers Between Binary and Decimal

Before converting numbers, understand how binary place values work.

## 1. Binary number system

Decimal uses base 10.

Binary uses base 2.

In decimal, place values increase by powers of 10:

```text
1000  100  10  1
```

In binary, place values increase by powers of 2:

```text
128  64  32  16  8  4  2  1
```

Each binary digit represents either 0 or 1.

## 2. Binary to decimal

Consider:

```text
0101 1110
```

Write the place values:

```text
Binary:       0  1  0  1  1  1  1  0
Place value: 128 64 32 16  8  4  2  1
```

Multiply each digit by its place value:

```text
0 × 128 = 0
1 × 64  = 64
0 × 32  = 0
1 × 16  = 16
1 × 8   = 8
1 × 4   = 4
1 × 2   = 2
0 × 1   = 0
```

Add everything:

```text
64 + 16 + 8 + 4 + 2 = 94
```

Therefore:

```text
0101 1110 (binary) = 94 (decimal)
```

### Another example

Convert `1001 0111` into decimal.

```text
128 + 16 + 4 + 2 + 1 = 151
```

Answer:

```text
1001 0111 = 151
```

## 3. Decimal to binary — Method 1

Repeatedly divide the number by 2.

Write down the remainders.

Finally, read the remainders from bottom to top.

Example: Convert 13 to binary.

```text
13 / 2 = 6 remainder 1
 6 / 2 = 3 remainder 0
 3 / 2 = 1 remainder 1
 1 / 2 = 0 remainder 1
```

Read from bottom to top:

```text
1101
```

Therefore:

```text
13 = 1101
```

### Another example: Convert 10

```text
10 / 2 = 5 remainder 0
 5 / 2 = 2 remainder 1
 2 / 2 = 1 remainder 0
 1 / 2 = 0 remainder 1
```

Read backwards:

```text
1010
```

## 4. Decimal to binary — Method 2

Find the largest power of 2 that is less than or equal to the number.

Example: Convert 13 into binary.

Powers of 2:

```text
128 64 32 16 8 4 2 1
```

The largest power of 2 not exceeding 13 is 8.

Now:

- 13 >= 8, so write 1. Remaining = 5.
- 5 < 4? No, 5 >= 4, so write 1. Remaining = 1.
- 1 < 2, so write 0.
- 1 >= 1, so write 1. Remaining = 0.

Therefore:

```text
8 4 2 1
1 1 0 1
```

Answer:

```text
13 = 1101
```

## 5. Binary addition

Binary addition follows simple rules:

| Calculation | Result |
|---|---|
| 0 + 0 | 0 |
| 0 + 1 | 1 |
| 1 + 0 | 1 |
| 1 + 1 | 10 |

Remember that `10` in binary means 2 in decimal.

When you get `1 + 1`, write 0 and carry 1 to the next column.

Example:

```text
   0110
 + 0111
 -------
   1101
```

Convert to decimal to verify:

```text
6 + 7 = 13
```

And `1101` is 13.

## 6. Signed integers and Two's Complement

So far, we have converted positive numbers.

But computers also need to represent negative numbers.

A common representation is called **Two's Complement**.

In modern C++, signed integers use two's complement representation.

### Converting a positive number

Consider 5 using 8 bits:

```text
0000 0101
```

### Converting -5

Step 1: Write the positive binary representation.

```text
0000 0101
```

Step 2: Flip every bit.

```text
1111 1010
```

Step 3: Add 1.

```text
1111 1010
       +1
---------
1111 1011
```

Therefore:

```text
-5 = 1111 1011
```

This is the 8-bit two's complement representation.

### Converting a negative binary number to decimal

Suppose we have:

```text
1111 1011
```

Step 1: Flip every bit.

```text
0000 0100
```

Step 2: Add 1.

```text
0000 0101
```

Step 3: Convert to decimal.

```text
5
```

Step 4: Since the original leftmost bit was 1, the number is negative.

Answer:

```text
-5
```

### Important: Signed vs unsigned

The same bit pattern can represent different numbers depending on the type.

For example:

```text
1111 1111
```

As an 8-bit unsigned integer:

```text
255
```

As an 8-bit signed two's complement integer:

```text
-1
```

The type tells C++ how to interpret the stored bits.

---




