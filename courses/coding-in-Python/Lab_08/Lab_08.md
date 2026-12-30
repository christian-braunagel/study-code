# Lab 8: Dictionaries

This lab focuses on the use of dictionaries in Python. You will learn how to create, manipulate, and process dictionaries through a series of coding tasks.

All the following sections of this lab are based on the following levels of dificulty:

🟢 __Simple__: A simple coding task that usually guides you step by step through the process and focuses on learning the basics. It should not take more than 15min to finish it. 

🟡 __Moderate__: A coding task that usually states a moderate problem to test your understanding and transfer skills from syntax to real-world applications. These tasks can be solved in about 30mins depending on your knowledge.

🔴 __Complex__: Quite a difficult or lengthy coding task that requires you to use the acquired knowledge of the previous tasks in a broader context or project. Such tasks might take up to a few hours to solve them.



## 🟢 Section I: Spare Parts Inventory

A maintenance department manages its spare parts inventory
using a dictionary. Each key represents a spare part, and
the corresponding value represents the quantity in stock.

```python
inventory = {
    "Bearing": 24,
    "Gear": 8,
    "Shaft": 15,
    "Seal": 4,
    "Bolt": 120
}
```

Consider the following four code snippets:

### Variant A

```python
for element in inventory:
    print(element)
```

### Variant B

```python
for element in inventory.keys():
    print(element)
```

### Variant C

```python
for element in inventory.values():
    print(element)
```

### Variant D

```python
for element in inventory.items():
    print(element)
```

### Tasks

1. Predict the output of each code snippet before executing it.
2. Execute each variant and verify your predictions.
3. Determine the data type of `element` in each variant
   using the built-in function `type()`.
4. Explain the differences between the four variants.
5. Which two variants produce identical output?

## 🟢 Section II – Process the Inventory

The maintenance department requires a minimum stock level
of 10 units for each spare part.

```python
minimum_stock = 10
```

Implement the following functionality using the specified
iteration mechanisms.

### Task 1 – Iterate over Keys

Iterate over the dictionary keys and access the corresponding
stock quantities using the keys.

Display the names and quantities of all spare parts whose
stock level is below the minimum stock level.

Expected output:

```text
Gear: 8 units
Seal: 4 units
```

### Task 2 – Iterate over Values

Use `values()` to iterate over the stock quantities.

Determine and display:

- The total number of spare parts in stock.
- The number of spare part types below the minimum stock level.

Expected output:

```text
Total stock: 171 units
Part types below minimum stock: 2
```

### Task 3 – Iterate over Key-Value Pairs

Reimplement Task 1 using `items()` and tuple unpacking.

Additionally, calculate and display how many units of each
spare part must be ordered to reach the minimum stock level.

Expected output:

```text
Gear: 8 units, order 2 units
Seal: 4 units, order 6 units
```

### Task 4 – Modify Dictionary Values

A delivery arrives containing enough spare parts to restore
the minimum stock level for all part types.

Iterate over the dictionary and increase all stock quantities
below the minimum stock level to exactly 10 units.

Modify the existing dictionary directly. Do not change
stock quantities that already meet the minimum requirement.

Expected output:

```text
{'Bearing': 24, 'Gear': 10, 'Shaft': 15, 'Seal': 10, 'Bolt': 120}
```

## Reflection Questions

- Which iteration variant is most suitable if only the
  values are required?
- Which variant is most suitable if both the keys and
  the corresponding values are required?
- Why is modifying the loop variable when iterating over
  `values()` insufficient to update the inventory?