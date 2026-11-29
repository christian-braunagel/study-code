# Section I: Safety Chain Example

| Step | Description |
|------|-------------|
| **Operational Situation** | The aircraft is on final approach and preparing for landing. |
| **Human Mistake** | A software developer implements an incorrect condition for evaluating the landing gear position. |
| **Fault** | The source code contains a bug that causes the retracted landing gear position to be interpreted as the extended position. |
| **Error** | The controller's internal state incorrectly indicates that the landing gear is already extended. |
| **Failure** | The landing gear control system does not initiate the extension of the landing gear when commanded by the flight crew. |
| **Failure Condition** | The aircraft is unable to perform a normal landing due to the unavailability of the landing gear. |
| **Accident** | The aircraft touches down with the landing gear retracted, resulting in structural damage and potential injuries to passengers and crew. |

### Answers to the Additional Questions

1. **Operational Situation**

   During cruise flight, the same fault may remain dormant or
   have no immediate safety-critical consequences, whereas
   during final approach it may significantly compromise
   aircraft safety.

2. **Mitigation Measures**

   Potential measures to interrupt the failure chain include:

   - Independent landing gear position monitoring
   - Redundant landing gear control systems
   - Cockpit warnings indicating an unsafe landing gear configuration
   - An alternative landing gear extension mechanism
   - Initiation of a go-around by the flight crew

---

# Section II: Assignment of FDAL and IDAL – Automatic Fuel Management System

## Task 1 – Assignment of FDAL

| Function | Failure Condition | Severity | Safety Objective | FDAL |
|----------|-------------------|----------|------------------|------|
| F1 | Misleading fuel quantity indication | Major | ≤ 10⁻⁵ per flight hour | C |
| F2 | Uncontrolled fuel transfer resulting in critical lateral imbalance | Catastrophic | ≤ 10⁻⁹ per flight hour | A |
| F3 | Loss of fuel consumption records | No Safety Effect | None | E |

Additionally, the loss of automatic fuel transfer is classified as
Major and is therefore associated with FDAL C.

## Task 2 – Assignment of IDAL

The following table presents one possible assignment, assuming that
the architectural independence and development assurance decomposition
criteria are satisfied.

| Item | Supported Functions | IDAL | Justification |
|------|---------------------|------|---------------|
| Fuel Quantity Sensors | F1, F2 | B | Contribute to the primary fuel transfer control path. Independent protection prevents erroneous sensor measurements from directly causing the catastrophic failure condition. |
| Fuel Management Computer | F1, F2, F3 | B | Implements multiple functions. Independent protection prevents erroneous transfer commands from directly causing the catastrophic failure condition. |
| Independent Imbalance Sensors | F2 | B | Provide independent measurement data required by the protection path. |
| Independent Safety Monitor, including its measurement chain | F2 | B | Provides an independent protection mechanism against uncontrolled fuel transfer. |
| Fuel Transfer Pump | F2 | B | Unintended pumping can be interrupted by the independent shut-off valve. |
| Safety Shut-off Valve | F2 | B | Provides independent physical interruption of fuel transfer. |
| Cockpit Display | F1 | C | Misleading fuel quantity indication may cause a Major failure condition. |
| Flight Data Logger | F3 | E | Has no safety-related function and cannot interfere with other items. |

### Rationale for Development Assurance Decomposition

The rationale behind the decomposition is that neither a development
error in the primary control path nor a development error in the
independent protection path can individually cause the catastrophic
failure condition.

Under the stated assumptions, development errors affecting both
independent paths would be necessary to cause the catastrophic
failure condition through this combination of events.

```mermaid
flowchart TD
    FC["Critical lateral fuel imbalance<br/>Catastrophic – FDAL A"]
    AND((AND))
    PCP["Erroneous fuel transfer<br/>Primary control path<br/>IDAL B items"]
    IPP["Failure to interrupt fuel transfer<br/>Independent protection path<br/>IDAL B items"]

    FC --- AND
    AND --- PCP
    AND --- IPP

    classDef catastrophic fill:#fee2e2,stroke:#dc2626,color:#000
    classDef primary fill:#dbeafe,stroke:#2563eb,color:#000
    classDef protection fill:#d1fae5,stroke:#059669,color:#000

    class FC catastrophic
    class PCP primary
    class IPP protection
```

The FDAL of the aircraft function remains A, even though the
individual items implementing the function may be assigned IDAL B.

## Task 3 – Architectural Considerations

### Question 1

**Why can the IDAL of an individual item potentially be lower than
the FDAL of the aircraft function?**

The FDAL is determined based on the severity of the failure
conditions associated with an aircraft or system function.

The IDAL, however, also considers the architecture through which
the function is implemented and the contribution of individual
items to the associated failure conditions.

An appropriate system architecture may ensure that a development
error in an individual item cannot independently cause the
associated severe failure condition.

Architectural measures that may support such a reduction include:

- Independent redundant channels.
- Independent monitoring mechanisms.
- Independent protection mechanisms.
- Fault containment mechanisms.
- Functional and physical segregation.

If the applicable development assurance decomposition criteria
are satisfied, individual items may be assigned a lower IDAL
than the FDAL of the function they implement.

### Question 2

**What conditions must be satisfied to justify a reduction of the
IDAL based on redundancy?**

Redundancy alone does not justify a reduction of the IDAL.

The following aspects must be considered:

- **Independence:** The redundant items must be sufficiently
  independent with respect to relevant development errors.

- **Single development errors:** A development error in an
  individual item must not independently cause the failure
  condition for which the reduced assurance level is claimed.

- **Common causes:** Potential common causes that could affect
  multiple redundant items must be identified and assessed.

- **Shared resources:** Shared hardware, software, communication
  interfaces, power supplies and requirements must not compromise
  the required independence.

- **Fault detection and handling:** Where the architectural
  mitigation relies on fault detection and handling, these
  mechanisms must be sufficiently effective and timely.

- **Safety assessment:** The effectiveness of the architecture
  and the required independence must be demonstrated through
  appropriate safety assessment and verification activities.



