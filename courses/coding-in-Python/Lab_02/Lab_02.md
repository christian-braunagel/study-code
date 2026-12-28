# Lab 2: Printing and Formatting in Python

This Lab focuses on the basics of printing and formatting output in Python. You will practice how to use the `print()` function, format strings using f-strings, and create a simple text-based dashboard.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.

## 🟢 Section I: USS Enterprise Status Dashboard

As a software developer aboard the USS Enterprise NCC-1701-D, you are tasked with developing a text-based status dashboard for the bridge crew.

Define variables with realistic example values for the following information:

- Ship class 
- Number of crew members 
- Number of mission days 
- Distance travelled in kilometres 
- Percentage of distance travelled at warp speed 
- Remaining range in light-years

Display the information in the console using the `print()` function. Meet the following requirements:

- Use **f-strings** to format the output into two left-aligned columns. All values in the second column must start at the same character position.
- Display the percentage with one decimal place and the remaining range with three decimal places.
- Use the **`sep`** parameter to separate the column headers with a vertical bar (`|`).

### Example output

```text
==============================================
    USS ENTERPRISE NCC-1701-D - DASHBOARD
==============================================
Name                        | Value
----------------------------------------------
Ship class                  | Galaxy
Crew members                | 1014
Mission days                | 1842
Distance travelled [km]     | 845723984520123
Warp travel [%]             | 87.4
Remaining range [ly]        | 1245.783
==============================================
```

Choose appropriate variable names and data types. You are free to choose your own example values.

## 🟢 Section II: USS Enterprise Extended Status Dashboard

As a software developer aboard the USS Enterprise NCC-1701-D, you are tasked with extending the existing status dashboard to support user input.

Modify your existing program so that the following values can be entered by the user:

- Ship class
- Number of crew members
- Remaining range in light-years

### Requirements

- Use the `input()` function with meaningful prompts to request the values from the user.
- Convert the user input to the appropriate data types where necessary.
- Display the entered values together with the remaining information in the existing formatted dashboard.
- Keep the remaining variables and their values unchanged.

Assume that the user always provides valid input. Input validation and exception handling are not required.

## 🟢 Section III: USS Enterprise: Debugging the Fuel Monitor

The engineering crew of the USS Enterprise has developed a small
program to monitor the ship's fuel reserves. However, the program
contains several bugs.

Your task is to identify and fix all bugs so that the program
produces the expected output.

### Source code

```python
# USS Enterprise - Fuel Monitor

ship_name = "USS Enterprise NCC-1701-D"
fuel_capacity = 5000.0

# Read user input
fuel_level = input("Enter current fuel level [t]: ")
fuel_consumption = float(input("Enter daily fuel consumption [t]: "))

# Calculate remaining fuel capacity and operating time
free_capacity = fuel_level - fuel_capacity
operating_time = fuel_level / fuel_consumption

# Display fuel status
print("========================================")
print("FUEL MONITOR - {ship_name}")
print("========================================")
print(f"{'Fuel capacity [t]':<25}", fuel_capacity, sep=" | ")
print(f"{'Current fuel level [t]':<25}", fuel_level, sep=" | ")
print(f"{'Free capacity [t]':<25}", free_capacity, sep=" | ")
print(f"{'Daily consumption [t]':<25}", fuel_consumption, sep=" | ")
print(f"{'Operating time [days]':<25}", f"{operating_time:.0f}", sep=" | ")
print("========================================)
```

### Tasks

- Identify and fix all bugs in the program.
- Explain the cause of each bug in a short comment.
- Verify your corrected program using the example below.

### Expected output

```text
Enter current fuel level [t]: 3500
Enter daily fuel consumption [t]: 120
========================================
FUEL MONITOR - USS Enterprise NCC-1701-D
========================================
Fuel capacity [t]         | 5000.0
Current fuel level [t]    | 3500.0
Free capacity [t]         | 1500.0
Daily consumption [t]     | 120.0
Operating time [days]     | 29.17
========================================
```

Assume that the user always provides valid, positive numerical input.