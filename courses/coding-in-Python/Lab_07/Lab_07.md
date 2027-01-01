# Lab 7: Sets

This lab focuses on the use of lists in Python. You will learn how to create, manipulate, and process lists through a series of coding tasks.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.



## 🟢 Section I: Machine Fault Analysis

### Task Description

Two industrial machines record fault codes during operation.
A fault may occur multiple times, resulting in duplicate
entries in the fault logs.

The following Python program analyzes the recorded fault codes
and determines:

- All unique fault codes of each machine.
- All fault codes that occurred in at least one machine.
- All fault codes that occurred in both machines.
- All fault codes that occurred exclusively in machine A.

The existing implementation uses lists, loops, and conditional
statements to perform these operations.

### Existing Implementation

```python
faults_a = [101, 203, 101, 305, 402, 203]
faults_b = [203, 501, 305, 501, 602]

unique_a = []
unique_b = []

# Determine unique fault codes
for fault in faults_a:
    if fault not in unique_a:
        unique_a.append(fault)

for fault in faults_b:
    if fault not in unique_b:
        unique_b.append(fault)

# Determine all fault codes
all_faults = unique_a.copy()

for fault in unique_b:
    if fault not in all_faults:
        all_faults.append(fault)

# Determine common fault codes
common_faults = []

for fault in unique_a:
    if fault in unique_b:
        common_faults.append(fault)

# Determine fault codes exclusive to machine A
exclusive_a = []

for fault in unique_a:
    if fault not in unique_b:
        exclusive_a.append(fault)

# Display results
print(f"Machine A: {unique_a}")
print(f"Machine B: {unique_b}")
print(f"All faults: {all_faults}")
print(f"Common faults: {common_faults}")
print(f"Exclusive to A: {exclusive_a}")
```

### Requirements

Write a new Python program that provides the same functionality
using sets instead of lists for the analysis.

1. Keep the original fault logs as lists.
2. Convert both fault logs into sets to eliminate duplicates.
3. Replace the existing loops and conditional statements with
   appropriate set operations.
4. Display the results.
5. Verify that your implementation produces the same fault
   codes as the original program.

Your implementation shall not contain any loops or conditional
statements.

Note that the order of elements in the output may differ
because sets are unordered collections.

## 🟢 Section II – Extend the Program

Extend your set-based implementation with the following
functionality:

1. Determine all fault codes that occurred exclusively in
   machine B.
2. Determine all fault codes that occurred in exactly one
   of the two machines.
3. Add a new fault code (701) to the set of machine A.
4. Remove fault code 101 from the set of machine A.
5. Repeat the fault analysis and display the updated results.

Use appropriate set operators and methods.

## Reflection Questions

- Why are sets more suitable than lists for this application?
- What happens if an existing fault code is added to a set?
- Would sets be suitable if the number of occurrences of each
  fault code had to be determined? Explain your answer.