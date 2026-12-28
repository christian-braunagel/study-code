# Lab 3: Operators and if-Statements in Python

This Lab provides a set of exercises to practice the use of operators and if-statements in Python. You will learn how to manipulate bits, use logical operators, and implement conditional statements to solve problems.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.

## 🟡 Section I: Sensor Status Byte

A sensor module provides a status byte stored in an integer variable.
The individual bits encode the following information:

| Bit(s) | Meaning |
|--------|---------|
| 7 | Error |
| 6 | Overtemperature |
| 5 | Undervoltage |
| 4 | Reserved (unused) |
| 0–3 | Measurement value (0–15) |

The following status byte is given:

`status = 0xA7`

### Tasks

1. Use bitwise operators and appropriate bit masks to determine:
   - Whether an error is present.
   - Whether an overtemperature condition is present.
   - Whether an undervoltage condition is present.
2. Extract the measurement value from bits 0–3.
3. Display the results of tasks 1 and 2 in the console.

Note: Bit numbering starts at 0, with bit 0 being the least
significant bit (LSB).

## 🟢 Section II: Implicit Type Conversion and Precision Loss

Consider the following Python program:

```python
x = 9007199254740993
y = 0.0

z = x + y

print(x)
print(z)
print(x == z)
```

### Tasks

1. Predict the output of the program without executing it.
2. Execute the program and compare the actual output with your prediction.
3. Determine the data types of `x`, `y`, and `z` using `type()`.
4. Explain why adding zero changes the numerical value in this example.
5. Modify the program so that the addition does not result in a loss of precision.

## 🟡 Section III: Simple Calculator

### Task Description

Write a Python program that:

1. Prompts the user to enter two floating-point numbers
2. Reads and converts the user input to the appropriate data type
3. Asks the user to choose an arithmetic operation
4. Performs the selected calculation
5. Prints the result to the terminal

The supported operations are:

- Addition (`+`)
- Subtraction (`-`)
- Multiplication (`*`)
- Division (`/`)

### Requirements

Your program should:

1. Use `input()` to prompt the user for both numbers.
2. Use explicit type conversion to convert the entered numbers to `float`.
3. Prompt the user for the desired arithmetic operator.
4. Use `if`, `elif`, and `else` statements to determine the selected operation.
5. Handle invalid arithmetic operators by displaying an appropriate error message.
6. Prevent division by zero and display an appropriate error message if necessary.
7. Compute the result based on the selected operation.
8. Use an f-string to output the operands and the result with two decimal places.

You may assume that the user always enters valid numbers.

### Example Output

```text
Enter the first number: 3
Enter the second number: 4
Enter an arithmetic operator (+, -, *, /): +

The result of 3.00 + 4.00 = 7.00
```

## 🟢 Section IV: Structural Pattern Matching

Adapt the program from Section I by replacing the `if-elif-else`
structure used to select the arithmetic operation with a `match-case`
statement.

Use a wildcard pattern (`case _:`) to handle invalid arithmetic operators.

All other requirements from Section I remain unchanged, including the
prevention of division by zero. The program's behavior and output
should remain identical.