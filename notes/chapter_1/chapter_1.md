## Statements
- - - 
A computer program is a sequence of instructions that tells a computer what to do. A statement is a type of instruction that causes the program to perform some action.

Most(but not all) statements in c++ end with a semicolon.

There are many different kinds of statements in C++:

    - Declaration statements
    - Jump statements
    - Expression statements
    - Compound statements
    - Selection statements (conditionals)
    - Iteration statements (loops)
    - Try blocks

In C++ set/collection of instructions is called a function. A function gets executed sequentially (from top to bottom).

**Rule** - 

Every program has a special function called **main**

When the program is run, every statement inside the main function is executed in sequential order.

Program typically terminates after the last statement inside the main function has been executed.

Functions are written to perform a specific job or some useful action. For example a function named max is used to find the maximum value from a give set of values.

---

## Comments

---

Comments should be used for three things. First for a given library or program or function, comments are best used to describe what the library,program or a function does. These are typically placed at the top of the file or library, or immediately preceding the function. For example:

    // This program calculates the student's final grade based on their test and homework scores.

    // This function uses Newton's method to approximate the root of a given equation.

    // The following lines generate a random item based on rarity, level, and a weight factor.

All of these comments give the reader a good idea of what the library, program, or function is trying to accomplish without having to look at the actual code. This is important when working as part of a team, where not everybody will be familiar with all of the code.

Within a library, program or function describes above comments can be used to describe how the code is going to accomplish its goal.

    /* To calculate the final grade, we sum all the weighted midterm and homework scores
    and then divide by the number of scores to assign a percentage, which is
    used to calculate a letter grade. */

Comments should be used to describe why the code is doing something. A bad statement comment explains what the code is doing.

Bad comment:

    // Set sight range to 0
    sight = 0;

Good comment:

    // The player just drank a potion of blindness and can not see anything
    sight = 0;

Finally, comments should be written in a way that makes sense to someone who has no idea what the code does. 

---

## Introduction to objects and variables
- - -
A program can acquire data in many ways, from a file or database, over a network or from the user.

In programming a single piece of data is called a value.

- Number (no quotes)
- Characters (single quotes)
- Text (double quotes)

Values which are directly places into the source code are called **literals**.

In C++ direct memory access is discouraged. Instead we access memory indirectly through an object. An object represents a region of storage that can hold a value.

We name our objects using an identifier. An object with a name is called a **variable**.

An object is used to store value in memory. A variable is an object that has a name (identifier).

In order to use a variable in our program, we need to tell the compiler that we want one. The most common way to do this is by use of a special kind of declaration called a definition.

Here’s an example of defining a variable named x:

    int x; // define a variable named x (of type int)

At the compile time when we encounter this statement, the complier make a note to itself that we want a variable named x and its datatype is int and in the future whenever we use the identifier x the compiler will know that we are referring to this variable.

At the run time each object is given a storage location(RAM or a CPU register) that it can use to store values. The process of reserving storage for an objects use is called allocation.

- - -

## Data types

---

A datatype determines what kind of value the object will store.

For example an integer is a number that can be written without a fractional component.

The data type of an object must be known at complie time so the compiler knows how much memory that object requires.

- - - 

## Variable assignment and initialization
- - -

After a variable has been defined, you can give it a  value using the = operator. This process is called **assignment** and the = operator is called the **assignement operator**.

    int width; // define an integer variable named width
    width = 5; // assignment of value 5 into variable width

    // variable width now has value 5

One dowside of assignment is that assigning a avlue to a just-defined object requires two statements; one to define the variable,and another to assign the value.

These two steps can be combined. When an object is created we can just provide an initial value for the object. This process is called **Initialization**.

    #include <iostream>

    int main()
    {
        int width { 5 };    // define variable width and initialize with initial value 5
        std::cout << width; // prints 5

        return 0;
    }
There are different forms of initializations
-
- **Default-initialization**
    - When no initializer is provided this is called default initialization. It leaves the variable with an intermediate value, sometimes called a "garbage value".

          int a;

- **Copy-initialization**
    - When an initial value is provided after an equals sign, this is called copy-initialization.

          int a = 5;

- **Direct-initialization**
    - When an initial value is provided inside parenthesis, this is called direct-initialization

          int a (5);

- **List-initialization**

    - This is the modern way of initializing objects, by using curly braces.

          int a {5};

    - list initialization disallows narrowing conversions for example -


    int main()
    { 
      // An integer can only hold non-fractional values.
      // Initializing an int with fractional value 4.5 requires the compiler to convert 4.5 to a value an int can hold.
      // Such a conversion is a narrowing conversion, since the fractional part of the value will be lost.

      int w1 { 4.5 }; // compile error: list-init does not allow narrowing conversion

      int w2 = 4.5;   // compiles: w2 copy-initialized to value 4
      int w3 (4.5);   // compiles: w3 direct-initialized to value 4

      return 0;
    }

- **Value-initialization and zero-initialization**

      int a {};

- List initialization is generally preferred over other initializations because it works in most cases, it disallows narrowing conversions, and it supports initialization with a list of values.


**Instantiation**
- 
It means that a variable has been created and initialized. An instantiation object is sometimes called an instance 
      