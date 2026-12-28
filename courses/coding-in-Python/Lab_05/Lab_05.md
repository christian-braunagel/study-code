# Lab 5: Cylinder Calculator

In this lab, you will develop a Python program that calculates the geometric and physical properties of a solid cylindrical component. You will implement your own functions, use the Python standard library, and organize your program into separate modules.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.


## Introduction

In mechanical engineering, geometric and physical properties
of components are frequently required for design and manufacturing.

In this exercise, you will develop a Python program that calculates
the properties of a solid cylindrical component. You will implement
your own functions, use the Python standard library, and organize
your program into separate modules.

## 🟢 Section I – Implement Your Own Functions

### Task Description

Write a Python program that calculates the following properties
of a solid cylinder:

| Property | Formula | Unit |
| --- | --- | --- |
| Cross-sectional area | A = π · r² | m² |
| Volume | V = A · h | m³ |
| Mass | m = ρ · V | kg |

Where:

- r is the radius of the cylinder in meters
- h is the height of the cylinder in meters
- ρ is the material density in kg/m³

### Requirements

1. Import the Python standard library module `math`.
2. Implement the following functions:

   | Function | Parameters | Return value |
   | --- | --- | --- |
   | `calculate_area` | radius | Cross-sectional area |
   | `calculate_volume` | radius, height | Volume |
   | `calculate_mass` | volume, density | Mass |

3. Use `math.pi` to calculate the cross-sectional area.
4. Call `calculate_area()` within `calculate_volume()` to
   avoid duplicating the calculation.
5. Use `return` to return the calculated values.
6. Prompt the user to enter the radius, height, and material
   density.
7. Call your functions and display the results using f-strings
   with four decimal places.

Do not use `input()` or `print()` inside the calculation functions.

You may assume that the user always enters valid positive numbers.

### Example Output

```text
=== Cylinder Calculator ===

Enter cylinder radius [m]: 0.1
Enter cylinder height [m]: 0.5
Enter material density [kg/m³]: 7850

Cross-sectional area:   0.0314 m²
Volume:                 0.0157 m³
Mass:                 123.3075 kg
```

## 🟢 Section II – Modularize Your Program

Separate the calculation functions from the user interaction
by creating your own Python module.

Use the following project structure:

```text
cylinder_calculator/
├── main.py
└── calculations.py
```

### Requirements

1. Move all three calculation functions into `calculations.py`.
2. Import the `math` module in `calculations.py`.
3. Import your own module in `main.py` using `import`.
4. Adapt the function calls to access the functions through
   the module's namespace.
5. Execute `main.py` and verify that the program still produces
   the same results.

Extend your `calculations.py` module with an additional function
named `calculate_radius(area)` that calculates the radius from
a given cross-sectional area:

r = √(A / π)

Use `math.sqrt()` to calculate the square root.

Call this function from `main.py` using the previously calculated
cross-sectional area and print the resulting radius.

Verify that the calculated radius corresponds to the original
radius entered by the user, allowing for floating-point rounding.

## 🟢 Section III – Alternative Import Mechanisms

Modify your program to explore different import mechanisms.

1. Import the `calculations` module using the alias `calc`
   and adapt all function calls accordingly.
2. Execute the program and verify the results.
3. Replace the import statement with `from ... import` to
   import the individual calculation functions directly.
4. Adapt all function calls and verify the results again.

The behavior and output of the program shall remain unchanged
when switching between the different import mechanisms.