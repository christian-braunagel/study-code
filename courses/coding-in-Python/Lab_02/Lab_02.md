# Lab 2: Basic Python Programming

This first Lab has the goal to get you started and help you to get more confidence in using the various tools needed to develop great Python code.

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