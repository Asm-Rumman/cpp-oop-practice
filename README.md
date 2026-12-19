# C++ OOP Practice

C++ classes, inheritance, virtual functions, operator overloading and smart pointers in one small program.

## Features
- Operator overloading: a Vec2 type with +, -, *, == and <<, and a Marks class with +
- Abstract base class Shape with virtual functions; Circle, Rectangle and Square
- Polymorphism through std::unique_ptr, no manual delete
- Compiles cleanly with -Wall -Wextra

## How to run
Needs a C++17 compiler (g++ or clang++).

~~~
g++ -std=c++17 -Wall -Wextra -o oop main.cpp
./oop
~~~

On Windows with MSVC, add #define _USE_MATH_DEFINES before the includes so that M_PI is available.
