# Lab 6: Lists

In this lab, you will develop a Python program that calculates the geometric and physical properties of a solid cylindrical component. You will implement your own functions, use the Python standard library, and organize your program into separate modules.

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