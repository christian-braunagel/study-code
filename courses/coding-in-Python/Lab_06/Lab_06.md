# Lab 6: Lists

This lab focuses on the use of lists in Python. You will learn how to create, manipulate, and process lists through a series of coding tasks.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.



## 🟢 Section I: Sensor Data Processing

## Task Description

**Complete this exercise without using an IDE or a Python interpreter.**

A temperature sensor in an industrial machine provides a series
of temperature measurements. Due to a calibration error, all
measurements are 2°C too low.

The following incomplete Python program shall:

1. Correct all temperature measurements by adding 2°C to each
   element of the existing list.
2. Create a separate list containing all corrected temperatures
   that exceed the critical temperature of 80°C.
3. Calculate the average of all corrected temperatures.
4. Display the results.

Complete the missing parts of the program marked with `TODO`.
Do not modify the existing code.

## Incomplete Program

```python
temperatures = [65, 78, 82, 71, 85, 76]
correction = 2
threshold = 80
critical_temperatures = []

# TODO 1: Iterate over the list and correct
# all temperature measurements.



# TODO 2: Iterate over the corrected temperatures
# and add all critical values to critical_temperatures.



# TODO 3: Calculate the average temperature.
average = ...

# Display the results
print(f"Corrected temperatures: {temperatures}")
print(f"Critical temperatures: {critical_temperatures}")
print(f"Average temperature: {average:.2f} °C")
print(f"Number of critical temperatures: {len(critical_temperatures)}")
```

## Expected Output

```text
Corrected temperatures: [67, 80, 84, 73, 87, 78]
Critical temperatures: [84, 87]
Average temperature: 78.17 °C
Number of critical temperatures: 2
```

## Additional Question

Would the following code also correct the elements of the
original list? Explain your answer.

```python
for temperature in temperatures:
    temperature += correction
```

## 🟢 Section II – Multiply Two Matrices

Matrices are widely used in mechanical engineering, robotics,
computer graphics, and numerical simulations.

In Python, matrices can be represented using nested lists,
where each inner list represents a row of the matrix.

In this exercise, you will develop a reusable Python module
for matrix operations and apply it to an engineering problem.

Do not use external libraries such as NumPy. Implement all
matrix operations yourself using nested lists and loops.

---

Consider the following two matrices:

$$
A = \begin{pmatrix}
1 & 2 & 3 \\
4 & 5 & 6
\end{pmatrix}
$$

$$
B = \begin{pmatrix}
7 & 8 \\
9 & 10 \\
11 & 12
\end{pmatrix}
$$

The elements of the resulting matrix C = A · B are
calculated by multiplying the corresponding elements of
a row of A and a column of B and summing the products.

$$
c_{ij} = \sum_{k=0}^{n-1} a_{ik} \cdot b_{kj}
$$

For example, the first element of matrix C is calculated as:

$$
c_{00} = 1 \cdot 7 + 2 \cdot 9 + 3 \cdot 11 = 58
$$

### Starting Code

```python
A = [
    [1, 2, 3],
    [4, 5, 6]
]

B = [
    [7, 8],
    [9, 10],
    [11, 12]
]

C = [
    [0, 0],
    [0, 0]
]

# TODO: Implement matrix multiplication

# TODO: Display the resulting matrix
```

### Tasks

1. Determine the number of rows and columns of matrices
   A, B, and C.
2. Implement matrix multiplication using three nested
   `for` loops.
3. Store the calculated values in the corresponding
   elements of matrix C.
4. Iterate over matrix C and display each row on a
   separate line.

### Hints

- The first loop iterates over the rows of matrix A.
- The second loop iterates over the columns of matrix B.
- The third loop calculates the sum of the products
  required for the current element of matrix C.
- Use `A[i][k]` and `B[k][j]` to access the corresponding
  matrix elements.

### Expected Output

```text
58 64
139 154
```

## 🟢 Section III – Dynamically Create Matrices

In the previous section, the dimensions of the result
matrix were known in advance. However, a generic matrix
multiplication algorithm must be able to create matrices
of different dimensions dynamically.

Implement the following function:

```python
def create_matrix(rows, columns, initial_value=0):
    # TODO: Create and return a matrix
```

The function shall create a matrix with the specified
number of rows and columns. All elements shall be
initialized with `initial_value`.

The parameter `initial_value` has a default value of 0,
which means that it can be omitted when calling the function.

### Requirements

1. Start with an empty list.
2. Check if the parameters `rows` and `columns` are positive integers.
3. Use nested loops to create the individual rows.
4. Use `append()` to add elements and rows.
5. Return the resulting matrix.
6. Ensure that each row is represented by a separate
   list object.

You may assume that the initial value is a number.

### Test Cases

```python
A = create_matrix(2, 3)
B = create_matrix(3, 2, 5)

print(A)
print(B)
```

Expected output:

```text
[[0, 0, 0], [0, 0, 0]]
[[5, 5], [5, 5], [5, 5]]
```

### Investigate Reference Behavior

Consider the following alternative implementation:

```python
matrix = [[0] * 3] * 2

matrix[0][0] = 99

print(matrix)
```

1. Predict the output before executing the code.
2. Execute the code and verify your prediction.
3. Explain why this approach is problematic.
4. Verify that your own `create_matrix()` function
   does not exhibit this behavior.

## 🟡 Section IV – Implement Generic Matrix Multiplication

Implement a reusable function that can multiply matrices
of arbitrary compatible dimensions.

```python
def multiply_matrices(A, B):
    # TODO: Determine matrix dimensions

    # TODO: Check whether multiplication is possible

    # TODO: Initialize the result matrix

    # TODO: Perform matrix multiplication

    # TODO: Return the result matrix
```

### Requirements

1. Determine the dimensions of both matrices using `len()`.
2. Check whether matrix multiplication is possible.
   The number of columns of A must equal the number
   of rows of B.
3. If the dimensions are incompatible, return `None`.
4. Use your `create_matrix()` function to initialize
   the result matrix.
5. Calculate the matrix product using nested loops.
6. Return the resulting matrix.
7. Do not modify the original matrices A and B.

You may assume that both input matrices are non-empty
and rectangular.

### Test Cases

Test your function with the matrices from Section I
and the following additional test cases.

**Test Case 1 – Compatible matrices**

```python
A = [
    [2, 3],
    [4, 5]
]

B = [
    [1, 2, 3],
    [4, 5, 6]
]
```

Expected result:

```text
14 19 24
24 33 42
```

**Test Case 2 – Incompatible matrices**

```python
A = [
    [1, 2, 3],
    [4, 5, 6]
]

B = [
    [1, 2],
    [3, 4]
]
```

Expected return value:

```text
None
```

**Test Case 3 – Identity matrix**

```python
A = [
    [2, 3],
    [4, 5]
]

I = [
    [1, 0],
    [0, 1]
]
```

Multiply A by I and verify that the result is equal
to the original matrix A.

## 🟢 Section V – Create a Matrix Operations Module

Move your matrix functions into a separate Python module
called `matrix_operations.py`.

Additionally, implement the following function:

```python
def print_matrix(matrix):
    # TODO: Display the matrix
```

The function shall display each row on a separate line
and format the individual elements using a fixed column
width and two decimal places.

For example:

```text
     58.00     64.00
    139.00    154.00
```

Your project shall have the following structure:

```text
matrix_project/
├── main.py
└── matrix_operations.py
```

The module `matrix_operations.py` shall contain:

- `create_matrix()`
- `multiply_matrices()`
- `print_matrix()`

The file `main.py` shall contain the matrix definitions,
function calls, and test cases.

Import your module using an alias

Adapt your existing program to use the functions
provided by the module.

Verify that all previous test cases still work.

## 🟡 Section VI – Engineering Application: Coordinate Rotation

In mechanical engineering and robotics, rotation matrices
are used to transform coordinates.

A point in a two-dimensional coordinate system can be
rotated counterclockwise around the origin by multiplying
its position vector by a rotation matrix.

The rotation matrix for an angle α is defined as:

$$
R(\alpha) = \begin{pmatrix}
\cos(\alpha) & -\sin(\alpha) \\
\sin(\alpha) & \cos(\alpha)
\end{pmatrix}
$$

The original position vector is:

$$
p = \begin{pmatrix}
x \\
y
\end{pmatrix}
$$

The rotated position vector is calculated as:

$$
p' = R(\alpha) \cdot p
$$

### Task 1 – Create a Rotation Matrix

Implement the following function in your
`matrix_operations.py` module:

```python
def create_rotation_matrix(angle_deg):
    # TODO: Convert degrees to radians

    # TODO: Create and return the rotation matrix
```

Use the functions provided by the Python `math` module:

- `math.radians()`
- `math.sin()`
- `math.cos()`

### Task 2 – Rotate a Point

Extend your main program to:

1. Ask the user to enter the x-coordinate of a point.
2. Ask the user to enter the y-coordinate of a point.
3. Ask the user to enter a rotation angle in degrees.
4. Represent the point as a 2 × 1 matrix.
5. Create the corresponding rotation matrix.
6. Multiply the rotation matrix by the position vector
   using your `multiply_matrices()` function.
7. Display the rotation matrix and the rotated coordinates.

You may assume that the user enters valid numeric values.

### Example Interaction

```text
Enter x-coordinate: 3
Enter y-coordinate: 2
Enter rotation angle in degrees: 90

Rotation matrix:
      0.00     -1.00
      1.00      0.00

Rotated coordinates:
x = -2.00
y = 3.00
```

Due to floating-point inaccuracies, values that are
mathematically zero may be represented by very small
positive or negative numbers.

### Task 3 – Verify the Implementation

Test your program with the following input values:

| x   | y   | Angle | Expected x | Expected y |
|-----|-----|-------|------------|------------|
| 3   | 2   | 0°    | 3          | 2          |
| 3   | 2   | 90°   | -2         | 3          |
| 3   | 2   | 180°  | -3         | -2         |
| 3   | 2   | 270°  | 2          | -3         |
| 1   | 0   | 45°   | 0.7071     | 0.7071     |

## Reflection Questions

- Why are three nested loops used for matrix multiplication?
- Why must each row of a matrix be a separate list object?
- What are the advantages of implementing matrix operations
  in a separate module?