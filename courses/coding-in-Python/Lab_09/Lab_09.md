# Lab 9: Call by Object Reference and Nested Data Structures

This lab focuses on the use of dictionaries in Python. You will learn how to create, manipulate, and process dictionaries through a series of coding tasks.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.



## 🟢 Section I: Test Bench Management

An engineering department operates a test bench to evaluate
mechanical components. A Python application shall be developed
to manage the test bench configuration, record measurements,
and track detected faults.

In this exercise, you will select suitable data types,
implement functions, and investigate how objects behave
when passed to functions.

The test bench application needs to store the following
information:

| Information | Example |
|---|---|
| Name of the test bench | TB-01 |
| Number of completed tests | 12 |
| Maximum permitted force in N | 500.0 |
| Whether the test bench is active | Yes |
| Fixed mounting position (x, y, z) in mm | 100, 50, 25 |
| Recorded force measurements in N | 420.5, 380.2, 510.8, 420.5 |
| Unique fault codes | F01, F03, F07 |
| Names of sensors and their current measurements | Force: 420.5, Speed: 1200.0, Pressure: 2.5 |

### Tasks

1. Select the most suitable Python data type for each
   piece of information.
2. Explain your decisions based on the following properties:
   - Mutability
   - Ordering
   - Support for duplicate elements
   - Access to individual elements
3. Create and initialize the corresponding variables.

Consider the following data types:

- `int`
- `float`
- `bool`
- `str`
- `complex`
- `list`
- `set`
- `dict`

Not every data type needs to be used.

## 🟢 Section II – Process Test Bench Data

Implement the following functions using the variables
and data types selected in Section I.

### Task 1 – Record a Measurement

```python
def record_measurement(measurements, value):
    # TODO
```

The function shall add a new measurement to the existing
collection of measurements.

Requirements:

- Preserve the order of the measurements.
- Allow duplicate measurements.
- Modify the existing collection directly.
- Do not return the collection.

Call the function with a new measurement of 450.0 N
and display the collection before and after the call.

### Task 2 – Register a Fault

```python
def register_fault(faults, fault_code):
    # TODO
```

The function shall register a fault code.

Requirements:

- Each fault code shall be stored only once.
- Registering an already existing fault code shall
  not create a duplicate.
- Modify the existing collection directly.
- Do not return the collection.

Test your function by registering the following fault codes:

```text
F03
F09
F09
```

Display the collection after the function calls.

### Task 3 – Update a Sensor Measurement

```python
def update_sensor(sensors, sensor_name, value):
    # TODO
```

The function shall update the measurement of an existing
sensor or register a new sensor if it does not yet exist.

Requirements:

- Each sensor shall be identified by its name.
- Modify the existing collection directly.
- Do not return the collection.

Perform the following updates:

| Sensor | New value |
|---|---:|
| Force | 450.0 |
| Temperature | 65.2 |

Display all sensor names and their corresponding
measurements after the function calls.

## 🟡 Section III – Investigate Call by Object Reference

### Task 1 – Increment the Test Counter

Consider the following implementation:

```python
def increment_counter(counter):
    counter += 1

completed_tests = 12

increment_counter(completed_tests)

print(completed_tests)
```

1. Predict the output before executing the program.
2. Execute the program and verify your prediction.
3. Explain why the function does not achieve the
   intended behavior.
4. Modify the function and the function call so that
   the counter is correctly incremented.

Expected output after your correction:

```text
13
```

### Task 2 – Reset the Measurements

Two developers propose different implementations
for deleting all recorded measurements.

**Implementation A**

```python
def reset_measurements(measurements):
    measurements = []
```

**Implementation B**

```python
def reset_measurements(measurements):
    measurements.clear()
```

Test each implementation independently using the
following starting values:

```python
force_measurements = [420.5, 380.2, 510.8]

reset_measurements(force_measurements)

print(force_measurements)
```

1. Predict the output of both implementations.
2. Execute both implementations.
3. Explain the difference between mutation and rebinding
   in this example.
4. Identify which implementation meets the requirement
   of clearing the existing list object.

### Task 3 – Analyze Measurements Without Side Effects

Implement the following function:

```python
def get_sorted_measurements(measurements):
    # TODO
```

The function shall return the measurements in ascending
order without modifying the original list.

Consider the following function call:

```python
force_measurements = [420.5, 380.2, 510.8]

sorted_measurements = get_sorted_measurements(
    force_measurements
)

print(force_measurements)
print(sorted_measurements)
```

Expected output:

```text
[420.5, 380.2, 510.8]
[380.2, 420.5, 510.8]
```

Explain why directly calling `measurements.sort()`
inside the function would violate the requirement.

## 🟡 Section IV – Evaluate Data Type Selection

The requirements of the test bench application change
over time.

For each of the following scenarios, determine whether
the previously selected data type is still suitable.
If necessary, propose a different data type.

Justify your decisions.

### Scenario A – Fault History

Instead of storing only unique fault codes, the application
must record every occurrence of a fault in chronological
order, including repeated occurrences.

### Scenario B – Fault Statistics

The application must store how often each fault code
has occurred.

For example:

```text
F01: 5 occurrences
F03: 2 occurrences
F07: 8 occurrences
```

### Scenario C – Unique Measurements

The application must determine which different force
values have been measured. Duplicate measurements and
their chronological order are irrelevant.

### Scenario D – Adjustable Mounting Position

The mounting position of the test bench is no longer
fixed. Individual coordinates must be directly modifiable.

## Reflection Questions

- Why is it important to select a suitable data type
  before implementing an algorithm?
- Does Python use different parameter passing mechanisms
  for mutable and immutable objects?
- What is the difference between modifying an object
  and assigning a different object to a parameter?
- When is it desirable for a function to modify an
  existing object, and when should it return a new object?