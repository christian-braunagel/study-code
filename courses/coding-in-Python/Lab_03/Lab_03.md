# Lab 3: Operators and if-Statements in Python

This Lab provides a set of exercises to practice the use of operators and if-statements in Python. You will learn how to manipulate bits, use logical operators, and implement conditional statements to solve problems.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.

## 🟢 Section I: Sensor Status Byte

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