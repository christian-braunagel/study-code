# Lab 5: Safety-critical Software Systems

This lab is designed to help you understand the unique challenges and considerations involved in developing safety-critical software systems.

🟢 __Simple__: A guided software engineering activity that introduces the basic concepts step by step. It should not take more than 15 - 20 minutes to finish.

🟡 __Moderate__: A software engineering activity that asks you to apply the concepts to a realistic team or project situation. These tasks can usually be completed in about 30 - 45 minutes, depending on your prior knowledge.

🔴 __Complex__: A more demanding or longer software engineering activity that requires you to combine concepts, make decisions as a team, and work through a broader project context. Such tasks might take up to a few hours to complete.


## 🟢 Section I: Safety Chain Example

# Exercise: Safety Chain – Landing Gear System

## Scenario

A commercial aircraft is approaching its destination airport.
During the final approach, the flight crew commands the extension
of the landing gear. However, due to a software defect in the
landing gear control system, the landing gear remains retracted.

## Task

Develop a complete safety chain for the given scenario, starting
with a potential human mistake during software development and
ending with a possible accident.

Describe each of the following steps and ensure that your
explanations form a consistent causal chain.

| Step                  | Description |
|-----------------------|-------------|
| Operational Situation |             |
| Human Mistake         |             |
| Fault                 |             |
| Error                 |             |
| Failure               |             |
| Failure Condition     |             |
| Accident              |             |

## Additional Questions

1. How could a different operational situation influence the
   severity of the failure condition?

2. How could the propagation of the failure chain be interrupted?
   Describe at least two potential mitigation measures.

---

# 🟡 Section II: Assignment of FDAL and IDAL – Automatic Fuel Management System

## Scenario

A commercial aircraft is equipped with an automatic fuel management system.
The system implements three aircraft functions:

- **F1 – Fuel quantity indication:** Determine the remaining fuel quantity
  and provide this information to the flight crew.
- **F2 – Automatic fuel transfer:** Control fuel transfer between tanks
  to maintain the aircraft's lateral balance.
- **F3 – Fuel consumption recording:** Record fuel consumption data for
  post-flight operational analysis.

During the preliminary safety assessment, the following potential
consequences have been identified:

| Function | Failure Scenario and Potential Consequences |
|----------|---------------------------------------------|
| F1 | Incorrect fuel quantity information may cause inappropriate flight planning decisions, resulting in a significant reduction of safety margins and increased flight crew workload. |
| F2 | Uncontrolled fuel transfer may cause a severe lateral imbalance, potentially resulting in loss of aircraft control and multiple fatalities. |
| F3 | Loss of fuel consumption records prevents post-flight efficiency analysis. |

## System Architecture

The system consists of the following items:

- **Fuel Quantity Sensors:** Measure the fuel quantity in the individual tanks.
- **Fuel Management Computer:** Processes sensor data, calculates fuel
  quantities and controls automatic fuel transfer.
- **Independent Imbalance Sensors**: Independently measure the fuel quantities or lateral fuel imbalance and provide measurement data to the safety monitor.
- **Independent Safety Monitor:** Evaluates the measurement data and commands the safety shut-off valve if critical limits are exceeded.
  imbalance and interrupts fuel transfer if critical limits are exceeded.
- **Fuel Transfer Pump:** Transfers fuel between the tanks.
- **Safety Shut-off Valve:** Independently interrupts fuel transfer when
  commanded by the safety monitor.
- **Cockpit Display:** Presents fuel quantity information to the flight crew.
- **Flight Data Logger:** Records fuel consumption data for post-flight analysis.

```mermaid
flowchart TD
    FQS[Fuel Quantity Sensors]
    FMC[Fuel Management Computer]
    ISM[Independent Safety Monitor]
    IIM[Independent Imbalance Measurement]
    FTP[Fuel Transfer Pump]
    SSV[Safety Shut-off Valve]
    CD[Cockpit Display]
    FDL[Flight Data Logger]

    FQS --> FMC
    FMC --> CD
    FMC --> FDL
    FMC -->|Transfer command| FTP
    IIM --> ISM
    ISM -->|Independent shut-off command| SSV
    FTP -->|Fuel flow| SSV

    classDef primary fill:#dbeafe,stroke:#2563eb,color:#000
    classDef protection fill:#d1fae5,stroke:#059669,color:#000
    classDef peripheral fill:#f3f4f6,stroke:#6b7280,color:#000

    class FQS,FMC,FTP primary
    class ISM,IIM,SSV protection
    class CD,FDL peripheral
```

### Architectural Assumptions

- The primary control path and the independent protection path are
  sufficiently independent with respect to development errors.
- The safety monitor can interrupt fuel transfer before a critical
  imbalance occurs.
- The fuel management computer cannot override the safety shut-off valve.
- The flight data logger cannot interfere with other system items.
- Loss of automatic fuel transfer can be compensated for by the flight
  crew and is classified as Major.
- For this exercise, consider only the specified failure conditions.

## Task 1 – Assignment of FDAL

Perform a simplified Functional Hazard Assessment (FHA) for each
aircraft function.

Identify the relevant failure condition, classify its severity,
determine the quantitative safety objective and assign the corresponding
Functional Development Assurance Level (FDAL).

| Function | Failure Condition | Severity | Safety Objective | FDAL |
|----------|-------------------|----------|------------------|------|
| F1       |                   |          |                  |      |
| F2       |                   |          |                  |      |
| F3       |                   |          |                  |      |


## Task 2 – Assignment of IDAL

Analyze the given system architecture and assign an appropriate
Item Development Assurance Level (IDAL) to each item.

Consider:

- The aircraft functions to which each item contributes.
- The consequences of individual development errors.
- The independence of the primary control and protection paths.
- The possibility of reducing development assurance levels through
  architectural mitigation.

| Item | Supported Functions | IDAL | Justification |
|------|---------------------|------|---------------|
| Fuel Quantity Sensors | | | |
| Fuel Management Computer | | | |
| Independent Imbalance Sensors | | | |
| Independent Safety Monitor | | | |
| Fuel Transfer Pump | | | |
| Safety Shut-off Valve | | | |
| Cockpit Display | | | |
| Flight Data Logger | | | |

## Task 3 – Architectural Considerations

Answer the following questions:

1. Why can the IDAL of an individual item potentially be lower than
   the FDAL of the aircraft function?

2. What conditions must be satisfied to justify a reduction of the
   IDAL based on redundancy?

