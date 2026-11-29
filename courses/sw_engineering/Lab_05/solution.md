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


