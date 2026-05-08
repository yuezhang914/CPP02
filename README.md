# CPP Module 02

## Overview

CPP Module 02 is part of the 42 C++ curriculum.

This project focuses on building a custom fixed-point number class step by step.  
The exercises are connected: each one adds a new layer of behavior on top of the previous one.

The main topics are:

- Orthodox Canonical Form
- Fixed-point numbers
- Integer and floating-point conversion
- Stream output overloading
- Comparison operator overloading
- Arithmetic operator overloading
- Increment and decrement operator overloading
- Static `min` and `max` member functions
- Const-correctness
- BSP: checking whether a point is inside a triangle

The project must follow the C++98 standard.

---

# Project Structure

Typical structure:

```text
ex00/
  Makefile
  main.cpp
  Fixed.hpp
  Fixed.cpp

ex01/
  Makefile
  main.cpp
  Fixed.hpp
  Fixed.cpp

ex02/
  Makefile
  main.cpp
  Fixed.hpp
  Fixed.cpp

ex03/
  Makefile
  main.cpp
  Fixed.hpp
  Fixed.cpp
  Point.hpp
  Point.cpp
  bsp.cpp
```

---

# Compilation

Each exercise should compile with:

```bash
c++ -Wall -Wextra -Werror -std=c++98
```

Common Makefile commands:

```bash
make
make clean
make fclean
make re
```

---

# Exercise 00: First Fixed Class

## Goal

The goal of `ex00` is to create the first version of the `Fixed` class in Orthodox Canonical Form.

At this stage, the class does not yet behave like a useful number.  
It only stores an internal integer value called the raw value.

---

## New Concepts

### Orthodox Canonical Form

A class in Orthodox Canonical Form provides four essential functions:

```cpp
Fixed(void);
Fixed(Fixed const & other);
Fixed & operator=(Fixed const & other);
~Fixed(void);
```

These functions control the basic lifecycle of an object:

- Default constructor: creates a new object with default values
- Copy constructor: creates a new object from an existing object
- Copy assignment operator: assigns one existing object to another existing object
- Destructor: destroys the object

This teaches how C++ objects are created, copied, assigned, and destroyed.

---

### Raw Value

The `Fixed` class stores its internal value as an integer:

```cpp
int _rawValue;
```

This value is called the raw value.

In `ex00`, it is just an internal integer.  
Later exercises use it to represent a fixed-point number.

---

### Fractional Bits

The class also stores the number of fractional bits:

```cpp
static const int _fractionalBits = 8;
```

This value is shared by all `Fixed` objects.

It means that the fixed-point number will reserve 8 binary bits for the fractional part.

---

### Getter and Setter

`ex00` introduces two member functions:

```cpp
int getRawBits(void) const;
void setRawBits(int const rawValue);
```

`getRawBits()` returns the internal raw value.  
`setRawBits()` changes the internal raw value.

This reinforces encapsulation: the internal value is private, so outside code accesses it through public member functions.

---

## What I Learned in ex00

- How to create a class in Orthodox Canonical Form
- The difference between construction, copy construction, assignment, and destruction
- How to use private data with public getter and setter functions
- How `static const` can be used for a shared class constant
- How to separate class declaration in `.hpp` and implementation in `.cpp`

---

# Exercise 01: Useful Fixed-Point Number

## Goal

The goal of `ex01` is to make the `Fixed` class more useful.

The class can now be created from:

```cpp
int
float
```

It can also convert itself back to:

```cpp
int
float
```

It can also be printed directly with `std::cout`.

---

## New Concepts

### Fixed-Point Representation

A fixed-point number stores a decimal-like number as an integer.

Because `_fractionalBits` is 8:

```text
2^8 = 256
```

The scale factor is 256.

The relationship is:

```text
raw value = real value * 256
real value = raw value / 256
```

Examples:

```text
10      -> raw value 2560
10.5    -> raw value 2688
42.42   -> raw value about 10860
```

This teaches how a decimal value can be represented using an integer.

---

### Integer Constructor

The integer constructor converts an integer into a fixed-point value:

```cpp
Fixed(int const value);
```

The conversion uses left shift:

```cpp
_rawValue = value << _fractionalBits;
```

Since `_fractionalBits` is 8, this is equivalent to:

```text
value * 256
```

---

### Float Constructor

The float constructor converts a floating-point value into a fixed-point value:

```cpp
Fixed(float const value);
```

The value is multiplied by 256 and rounded:

```cpp
_rawValue = static_cast<int>(roundf(value * (1 << _fractionalBits)));
```

`roundf` is used because the internal raw value is an integer, so the decimal result must be rounded before storing it.

---

### `roundf`

`roundf` comes from:

```cpp
#include <cmath>
```

It rounds a `float` value to the nearest whole value.

In this project, it is used when converting from `float` to fixed-point raw value.

---

### `toFloat`

```cpp
float toFloat(void) const;
```

This function converts the internal raw value back to a floating-point value:

```cpp
return static_cast<float>(_rawValue) / (1 << _fractionalBits);
```

It divides the raw value by 256.

---

### `toInt`

```cpp
int toInt(void) const;
```

This function converts the fixed-point value back to an integer.

It can use right shift:

```cpp
return _rawValue >> _fractionalBits;
```

This removes the fractional part.

---

### Stream Insertion Operator

`ex01` overloads the stream insertion operator:

```cpp
std::ostream & operator<<(std::ostream & output, Fixed const & number);
```

This makes it possible to write:

```cpp
std::cout << number << std::endl;
```

The operator prints the floating-point representation of the `Fixed` object.

---

## What I Learned in ex01

- How fixed-point numbers work
- Why `_fractionalBits = 8` creates a scale factor of 256
- How to convert `int` to fixed-point
- How to convert `float` to fixed-point
- How to convert fixed-point back to `int` and `float`
- How `roundf` helps preserve precision during conversion
- How to overload `operator<<` for output

---

# Exercise 02: Operator Overloading

## Goal

The goal of `ex02` is to make the `Fixed` class behave more like a real numeric type.

After this exercise, `Fixed` objects can be compared, added, subtracted, multiplied, divided, incremented, decremented, and passed to `min` and `max`.

This is the main operator overloading exercise of the module.

---

## New Concepts

### Comparison Operators

The following comparison operators are overloaded:

```cpp
>
<
>=
<=
==
!=
```

Examples:

```cpp
if (a < b)
    std::cout << "a is smaller" << std::endl;
```

Since all `Fixed` objects use the same scale factor, comparison can be done directly using `_rawValue`.

For example:

```text
1.5 -> raw value 384
2.0 -> raw value 512
```

So:

```text
1.5 < 2.0
```

is the same as:

```text
384 < 512
```

---

### Arithmetic Operators

The following arithmetic operators are overloaded:

```cpp
+
-
*
/
```

Examples:

```cpp
Fixed c = a + b;
Fixed d = a * b;
```

Addition and subtraction can be done using raw values directly:

```cpp
result.setRawBits(this->_rawValue + other.getRawBits());
```

Multiplication and division require extra care because the raw values are already scaled by 256.

A simple implementation can convert both values to `float`, perform the operation, and return a new `Fixed`:

```cpp
return Fixed(this->toFloat() * other.toFloat());
return Fixed(this->toFloat() / other.toFloat());
```

This is easy to understand and works well for the project examples.

A more fixed-point-style implementation can work directly with raw values, but it must correctly handle the scale factor.

---

### Prefix Increment

The prefix increment operator is:

```cpp
++a
```

It is implemented as:

```cpp
Fixed & operator++(void);
```

It increases the raw value first, then returns the current object.

For `Fixed`, incrementing means increasing by the smallest representable value:

```text
1 / 256 = 0.00390625
```

So `++a` increases `_rawValue` by 1.

---

### Postfix Increment

The postfix increment operator is:

```cpp
a++
```

It is implemented as:

```cpp
Fixed operator++(int);
```

The `int` parameter is only used to distinguish postfix increment from prefix increment.

Postfix increment returns the old value, then increases the current object.

---

### Prefix Decrement

The prefix decrement operator is:

```cpp
--a
```

It decreases `_rawValue` by 1 first, then returns the current object.

---

### Postfix Decrement

The postfix decrement operator is:

```cpp
a--
```

It returns the old value first, then decreases `_rawValue` by 1.

---

### Static `min` and `max`

`ex02` adds four static member functions:

```cpp
static Fixed & min(Fixed & first, Fixed & second);
static Fixed const & min(Fixed const & first, Fixed const & second);
static Fixed & max(Fixed & first, Fixed & second);
static Fixed const & max(Fixed const & first, Fixed const & second);
```

They return a reference to the smaller or greater object.

They are `static` because they belong to the class itself, not to one specific object.

They are called like this:

```cpp
Fixed::max(a, b);
```

---

### Const and Non-Const Overloads

There are two versions of `min` and two versions of `max`:

- One version for normal objects
- One version for const objects

This allows both of these to work:

```cpp
Fixed a;
Fixed b;
Fixed::min(a, b);
```

and:

```cpp
Fixed const a(1);
Fixed const b(2);
Fixed::min(a, b);
```

This teaches const-correctness in function overloads.

---

## What I Learned in ex02

- How to overload comparison operators
- How to overload arithmetic operators
- Why raw values can be used directly for comparison
- Why multiplication and division need special care with the scale factor
- The difference between prefix and postfix increment
- The difference between prefix and postfix decrement
- Why postfix operators return the old value
- How to use static member functions
- Why `min` and `max` return references
- Why const and non-const overloads are both needed

---

# Exercise 03: BSP

## Goal

The goal of `ex03` is to use the `Fixed` class in a geometric problem.

This exercise introduces a `Point` class and a `bsp` function.

```cpp
bool bsp(Point const a, Point const b, Point const c, Point const point);
```

The function checks whether `point` is strictly inside the triangle formed by `a`, `b`, and `c`.

If the point is outside, on an edge, or on a vertex, the function must return `false`.

---

## New Concepts

### Point Class

The `Point` class represents a 2D point.

It stores two coordinates:

```cpp
Fixed const _x;
Fixed const _y;
```

The coordinates are `Fixed` values, which means this exercise reuses the custom numeric type from the previous exercises.

---

### Const Member Variables

The coordinates are const:

```cpp
Fixed const _x;
Fixed const _y;
```

This means that once a `Point` is created, its coordinates cannot be changed.

This represents the idea that a point has a fixed position.

---

### Initializer List

Because `_x` and `_y` are const members, they must be initialized in the constructor initializer list:

```cpp
Point::Point(void) : _x(0), _y(0)
{
}
```

They cannot be assigned later inside the constructor body.

---

### Copy Assignment in `Point`

`Point` still needs a copy assignment operator because the subject requires Orthodox Canonical Form.

However, since `_x` and `_y` are const, they cannot be changed after construction.

So the assignment operator usually does not modify the coordinates.

---

### BSP

BSP stands for:

```text
Binary Space Partitioning
```

In this exercise, it is used only as the name of the function.  
The task is not to build a full BSP tree, but to check whether a point is inside a triangle.

---

### Same-Side Method / Signed Area Method

A triangle can be seen as three directed edges.

A point is inside the triangle if it lies on the same relative side of all three edges.

One way to check this is to compute signed area values.

A signed area value can be:

```text
positive
negative
zero
```

Meaning:

- Positive: the point is on one side of the directed edge
- Negative: the point is on the other side
- Zero: the point is on the line

If any signed area is zero, the point is on an edge, so the function returns `false`.

If the signs are mixed, the point is outside.

If all signs are consistent and none are zero, the point is inside.

---

## What I Learned in ex03

- How to use one custom class inside another custom class
- How to store point coordinates using `Fixed`
- Why const member variables require initializer lists
- Why copy assignment is limited when a class has const members
- How to check whether a point is strictly inside a triangle
- How signed area can be used to check point position
- Why points on edges or vertices must return `false`

---

# Overall Learning Outcomes

By completing this module, I learned:

- How object lifecycle works in C++
- How the Orthodox Canonical Form structures a class
- How to build a custom fixed-point number type
- How binary fractional bits create a scale factor
- How to convert between raw values, integers, and floats
- How to overload operators for custom classes
- How to make a custom class behave like a numeric type
- How prefix and postfix operators differ
- How to write and use static member functions
- How to write const-correct code
- How to use initializer lists for const members
- How to solve a simple geometry problem using custom classes
- How to organize a multi-exercise C++98 project

---

# Contributor

yuezhang914
