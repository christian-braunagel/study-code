# Lab 5: Random Particle Simulation with Pointers

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it.

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.

## 🟢 Section I: Pointers and Pointer-to-Pointer
Given the following code:
```c
#include <stdio.h>

int main(void) {
    int x = 10;
    int *p = &x;
    int **pp = &p;

    // TODO: complete the output statements
    printf("x = %d\n", ???);
    printf("x via p = %d\n", ???);
    printf("x via pp = %d\n", ???);

    return 0;
}
```
### Tasks:
1. Replace the ??? so that the value of x is printed:
   - directly
   - via the pointer p
   - via the pointer-to-pointer pp
2. Then change the value of x via pp to 42.
3. Print x again and verify the result.
4. What are the types of the following expressions?
- x
- p
- *p
- pp
- *pp
- **pp

## 🟢 Section II: String Manipulation with Pointers

Write a short program following these steps:
1. Creates a string with the content: "Curly bird catches the worm".
2. Create a pointer to this string.
3. Print out both contents. What did you notice? What two things do they both have in common?
4. Use the pointer and change the first two letters to 'E' and 'a'. What is this syntax called?
5. Write a function that takes a string as input.
6. The function should change the second letter of the string to 'c'.
7. Call the function with a string literal "AAtions speak louder than words" directly as parameter. What happens and why?
8. Resolve the issue from point 7.

## 🟡 Section III: Command-Line Arguments

Write a C program called `args` that:

1. Uses the following main function signature:
```c
int main(int argc, char **argv)
```
2. Expects at least one command-line argument in `argv` (excluding the program name).
3. Iterates over all provided arguments by using
   - array indexing with [ ]

   and in a second version of the program by using
   - pointer dereferencing
4. Prints for each argument:
   - its index
   - its address
   - the content
   - its length (number of characters, excluding the null terminator)
5. Write a short explanation into the source code of the relation between indexing (using []) and pointer dereferencing.
6. Write a short explanation into the source code of the relation between arrays and pointers.


### Example Usage and Output:
```bash
$ ./args hello world
Argument 0 at address "000001A174C03D00" has content: C:\Users\Braunagel\Projects\Lab_5\solution\args.exe (length: 51)
Argument 1 at address "000001A174BFD990" has content: hello (length: 5)
Argument 2 at address "000001A174BFAE00" has content: world (length: 5)
```
__Explanation of the usage and output__: The program is called args.exe and is called with two arguments in the example: "hello" and "world".

The program then prints the index, address, content, and length of each argument.

### Constraints
- Do not modify the contents of argv
- Do not use global variables
- Use standard C library functions only

## 🔴 Section IV: 1D Particle Simulation with Pointers

### Introduction
In this exercise, you will simulate a simple 1D particle system using pointers in C.  
Each particle can move randomly either left or right at each discrete time step.  
You will practice:

- Using pointers to manipulate arrays
- Pointer dereferencing and pointer arithmetic
- Handling collisions
- Implementing a discrete-time simulation

### Requirements

1. Create an integer array initialized with zeros.
2. Place **three particles** at positions 2, 4, and 6 (set array values to 1 at these indices).

__Note__: If you place the particles with an odd distance, they will never collide.

3. Create a pointer pointing to the first element of the array.
4. Create a **temporary array** and a **temporary pointer** to it to help you create and store the next state of the simulation.
5. Simulate in **discrete time steps** by using a loop in which each iteration represents a time step. For each step:
   - Print the current field (1 for particle, 0 for empty).
   - Move each particle randomly to the left or right by one cell.
   - Ensure particles **do not move out of bounds** but stay at the edge of the field.
   - If multiple particles move into the same cell, remove both of them (set cell to 0). This is called a collision and should be printed on the terminal (see example below).
6. Do **not** use structs
7. Use `<stdlib.h>` and `<time.h>` for random number generation.

### Example Output:

Time 0: 0 0 1 0 1 0 1 0 0 0 

Time 1: 0 1 0 0 0 1 0 1 0 0

Collision on index 6

Time 2: 0 0 1 0 0 0 0 0 0 0

Time 3: 0 1 0 0 0 0 0 0 0 0


### Hints

- Use pointer dereferencing: `*(p_field + i)` to access elements.
- Use pointer arithmetic for both reading and writing.
- Generate random movement with `rand()`.
- Handle collisions after all movements are applied.

