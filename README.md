# Object-Oriented Programming Coursework

A curated collection of C++ assignments and exercises completed during the
Object-Oriented Programming course in 2023. The repository demonstrates class
design, inheritance, polymorphism, operator overloading, dynamic memory
management, recursion, and basic algorithms.

## Featured projects

### Command-line chess

An interactive chess application that models the board and pieces with C++
classes. It parses algebraic-style moves, alternates player turns, validates
piece-specific movement, checks paths, and supports captures.

Source: [`projects/chess`](projects/chess)

### Virtual file system

A terminal-based file system simulation built around an abstract `File` type
and concrete regular-file, linked-file, and directory classes. The shell
supports commands such as `ls`, `ls -R`, `cd`, `mkdir`, `cat`, `cp`, `link`,
and `rm`, and serializes the directory structure between sessions.

Source: [`projects/virtual-file-system`](projects/virtual-file-system)

## Exercises

The smaller examples are grouped by concept:

- `basics`: class construction and encapsulation
- `memory-management`: pointers, dynamic arrays, copy construction, assignment,
  and destruction
- `operator-overloading`: arithmetic, comparison, stream, assignment, and
  concatenation operators
- `polymorphism`: a shared shape interface with overridden area and perimeter
  behavior
- `recursion`: Fibonacci, factorial, and recursive summation
- `algorithms`: binary search and sorted-order checking

## Build

The repository uses CMake and requires a C++17-compatible compiler.

```bash
cmake -S . -B build
cmake --build build
```

Run a compiled example from the `build` directory, for example:

```bash
./build/chess
./build/virtual_file_system
./build/shape_polymorphism
```

The virtual file system reads and writes `terminal_file.txt` relative to the
directory from which it is launched.

## Repository organization

Generated executables, IDE-specific user settings, duplicate prototypes, and
unfinished drafts were removed from the active tree. Their original versions
remain available through the Git history.

