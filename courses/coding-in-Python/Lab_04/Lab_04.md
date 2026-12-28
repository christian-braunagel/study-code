# Lab 4: Bisection Method for Root Finding in Python

In this lab, you will implement the bisection method, a numerical technique for finding roots of continuous functions. You will learn how to define functions, use loops and conditional statements, and handle user input in Python.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.

## Introduction to Root Finding Using the Bisection Method

The bisection method is a numerical method for approximating a root
of a continuous mathematical function.

A root is a value of x for which:

f(x) = 0

The method starts with an interval [a, b] in which the function
changes its sign, meaning that:

f(a) * f(b) < 0

According to the intermediate value theorem, a continuous function
must have at least one root within this interval.

The basic idea of the bisection method is to repeatedly divide the
interval into two halves and select the half in which the function
changes its sign.

In each iteration:

1. Calculate the midpoint of the interval:

   c = (a + b) / 2

2. Evaluate the function at the midpoint.
3. If f(c) = 0, the root has been found.
4. If f(a) and f(c) have opposite signs, continue with [a, c].
5. Otherwise, continue with [c, b].

By repeating these steps, the interval becomes smaller and the
approximation of the root becomes more accurate.

## 🟢 Section I – Single Bisection Step

### Task Description

Write a Python program that performs a single iteration of the
bisection method for the following mathematical function:

f(x) = x² - 2

Use the following initial interval:

- a = 1.0
- b = 2.0

### Requirements

Your program should:

1. Define variables for the lower and upper interval boundaries.
2. Calculate the function values at both interval boundaries.
3. Check whether the function changes its sign within the interval.
   Also check whether either boundary is already a root.
4. Calculate the midpoint c if a valid interval has been provided
   and neither boundary is a root.
5. Calculate the function value at the midpoint.
6. Use `if`, `elif`, and `else` statements to determine whether:
   - the midpoint is a root,
   - the root is located in the left half of the interval, or
   - the root is located in the right half of the interval.
7. Update the corresponding interval boundary if necessary.
8. Print the midpoint, its function value, and the updated interval.

### Example Output

```text
Initial interval: [1.000000, 2.000000]

Midpoint: 1.500000
Function value: 0.250000

Updated interval: [1.000000, 1.500000]
```

## 🟢 Section II – Iterative Bisection Method

### Task Description

Extend the program from Section I to repeatedly perform the
bisection step until the root has been approximated with a
specified accuracy.

Use the following tolerance:

```python
tolerance = 0.000001
```

The tolerance defines the maximum permitted width of the final
interval.

### Requirements

Your program should:

1. Use a `while` loop to repeat the bisection step as long as
   the interval width (b - a) is greater than the tolerance.
2. Calculate the midpoint and the corresponding function value
   in each iteration.
3. Use conditional statements to determine which interval
   boundary needs to be updated.
4. Use `break` to terminate the loop early if an exact root
   is found.
5. Use a counter to track the number of iterations.
6. Print the iteration number, the interval boundaries, the
   midpoint, and the function value in each iteration.
7. After the loop has terminated, calculate the midpoint of
   the final interval as the approximation of the root.
   If an exact root was found, use that value instead.
8. Print the approximated root, its function value, and the
   total number of iterations.

Use f-strings to format floating-point values with six decimal
places.

### Example Output

```text
Iteration   a          b          c          f(c)
1           1.000000   2.000000   1.500000    0.250000
2           1.000000   1.500000   1.250000   -0.437500
3           1.250000   1.500000   1.375000   -0.109375
4           1.375000   1.500000   1.437500    0.066406
...

Approximated root: 1.414214
Function value:    0.000000
Iterations:        20
```

## 🟡 Section III – User-Defined Parameters

Extend your program so that the user can specify the initial
interval boundaries and the tolerance.

### Requirements

1. Use `input()` to obtain the lower boundary, upper boundary,
   and tolerance from the user.
2. Convert the user input to the appropriate data types.
3. Verify that:
   - the lower boundary is smaller than the upper boundary,
   - the tolerance is greater than zero, and
   - the function changes its sign within the interval or
     one of the boundaries is already a root.
4. Display an appropriate error message if any of these
   requirements are not satisfied.
5. Introduce a maximum number of 100 iterations to prevent
   excessive or endless execution.
6. Inform the user whether the desired tolerance was reached,
   an exact root was found, or the maximum number of iterations
   was reached.

You may assume that the user always enters valid, finite numbers.
 