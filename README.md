# Demonstration of Virtual Table Issues with Conditional Compilation

This project demonstrates a problem that can occur when using conditionally compiled virtual functions in C++. The issue is related to offsets in the virtual table when:

1. A base class has a virtual function wrapped in `#ifdef USE_DEBUG`
2. Different libraries are compiled with different values of the USE_DEBUG macro
3. These libraries interact with the same objects

## Project Structure

- `Base.h` - Base class with virtual functions, one of which is wrapped in `#ifdef USE_DEBUG`
- `Derived.h` - Derived class that overrides the conditionally compiled function
- `Lib.cpp` - Library source code that is compiled twice with different flags
- `main.cpp` - Main file demonstrating the problem
- `CMakeLists.txt` - Project build file

## Building the Project

```bash
mkdir build
cd build
cmake ..
make
```

## Problem Description

When objects are created in a library with one set of macro definitions and used in a library with a different set of definitions, virtual table problems occur:

1. An object created in a library with USE_DEBUG has a virtual table with the getDebugInfo() function
2. A library without USE_DEBUG expects a virtual table without the getDebugInfo() function
3. Result: offset mismatch in the virtual table and incorrect function calls

In this project:
- LibWithDebug is compiled with USE_DEBUG and has the getDebugInfo() function
- LibWithoutDebug is compiled without USE_DEBUG and doesn't have the getDebugInfo() function

When an object created in one library is used in another, there is a mismatch in virtual tables, leading to undefined behavior.