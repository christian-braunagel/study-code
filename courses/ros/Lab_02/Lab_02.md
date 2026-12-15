# Lab 2 — Develop a ROS 2 mobile robot application

Extend the mobile robot application from the lecture into a working two-dimensional robot simulation. You will implement movement, obstacle measurements, a graphical operator interface, a reset service, custom interfaces, autonomous navigation and configurable control parameters.

Complete the [ROS 2 Setup Guide](../setup_guide_ros2.md) and Lab 1 before starting. Use ROS 2 Lyrical, Ubuntu Bash and Python.

Continue working in `~/mobile_robot_ws`. The existing `distance_sensor` and `robot_controller` nodes from the lecture are your starting point. Implement the functionality yourself; the commands and code fragments below are scaffolding, not complete solutions. In every section, document your answers in a Markdown file or other fitting format. Include screenshots, relevant code excerpts and observed test results when requested.

| Level | Sections | Outcome |
| --- | --- | --- |
| 1 — Basic | 1–3 | Moving robot with live visualization |
| 2 — Intermediate | 4–5 | Simulated obstacles, closed-loop control and reset |
| 3 — Advanced | 6–8 | Custom interfaces, autonomous navigation, action client and parameters |
| 4 — Integration | 9 | Reproducible, working application |

Complete Levels 1–4 in order. Sections 5–9 introduce Python APIs not yet implemented in the lecture; use the hints and the [ROS 2 Lyrical documentation](https://docs.ros.org/en/lyrical/) when needed.

## 1. Verify the starting point — Basic

Build your existing workspace in a fresh terminal with only the ROS underlay sourced.

```bash
source /opt/ros/lyrical/setup.bash
cd ~/mobile_robot_ws
colcon build --symlink-install
```

In every new execution terminal, activate the overlay:

```bash
source ~/mobile_robot_ws/install/setup.bash
```

Start `distance_sensor` and `robot_controller` in separate terminals. Verify that the sensor publishes `std_msgs/msg/Float32` on `/distance` once per second and that the controller reports whether an obstacle is closer than 1.0 m. At this stage the distances are random, as in the lecture.

```mermaid
flowchart LR
    S[distance_sensor] -->|Float32| D([/distance]) --> C[robot_controller]
```

### Documentation

- Include a screenshot of the running nodes and their connection in `rqt_graph`.
- Explain which callbacks are triggered by the timer and by incoming messages.
- Stop both nodes before continuing.

## 2. Implement the robot simulator — Basic

Create `src/robot_simulation/robot_simulation/robot_simulator.py`. Implement a `RobotSimulator` class derived from `Node`. The simulator owns the robot's state; no other node may directly modify its position.

Use a simplified differential-drive kinematic model. The robot starts at `(0, 0)` with heading `theta = 0`, facing the positive x-axis. Positions are in metres, angles in radians, linear velocity in m/s and angular velocity in rad/s.

```text
                  y
                  ^
                  |       heading
                  |      /
                  |     / theta
                  |    R----------> local reference to +x
                  |
                  +------------------------> x
```

- Subscribe to `/cmd_vel` using `geometry_msgs/msg/Twist`. Store `msg.linear.x` as `v` and `msg.angular.z` as `omega`. Initialize both to zero.
- Create a timer with a period of 0.1 s. In its callback, update the state and normalize the heading using the following equations (fixed simulation time step):

```text
x_new     = x + v * cos(theta) * dt
y_new     = y + v * sin(theta) * dt
theta_new = theta + omega * dt
theta_new = (theta_new + math.pi) % (2 * math.pi) - math.pi
```

Use the old heading for both position updates as defined by the explicit Euler method. Normalize the heading to the interval `[-pi, pi)`. Use `math.sin`, `math.cos` and `math.pi`.

The `RobotSimulator` should not only be a subscriber to `/cmd_vel`, but also a publisher on `/pose`. For that:

- Create a publisher on `/pose` using `geometry_msgs/msg/Pose`.
- Inspect the message definition using:

```bash
ros2 interface show geometry_msgs/msg/Pose
```

- Publish the current robot state within the timer callback after updating the pose. Publish the pose even when the robot is stationary.
- Since `geometry_msgs/msg/Pose` represents a three-dimensional position and orientation, set the z-coordinate to zero and convert the planar heading `theta` into a quaternion using the following equations:

```text
position.x = x
position.y = y
position.z = 0.0

orientation.x = 0.0
orientation.y = 0.0
orientation.z = sin(theta / 2)
orientation.w = cos(theta / 2)
```

The robot's internal state remains two-dimensional. The quaternion conversion is only required to represent its orientation using the standard ROS 2 `Pose` message.

- Add `geometry_msgs` to `robot_simulation/package.xml`:

```xml
<depend>geometry_msgs</depend>
```

- Register the executable in its existing `setup.py`:

```python
'robot_simulator = robot_simulation.robot_simulator:main',
```

Keep the existing entry points. Rebuild and source the workspace after changing package metadata or adding executables. Use the node initialization and shutdown pattern from the lecture.

Start the simulator alone:

```bash
ros2 run robot_simulation robot_simulator
```

In another terminal, publish a velocity command continuously:

```bash
ros2 topic pub -r 10 /cmd_vel geometry_msgs/msg/Twist '{linear: {x: 0.5}, angular: {z: 0.0}}'
```

Observe `/pose` in a third terminal:

```bash
ros2 topic echo /pose
```

Stop the publisher after approximately four seconds. Send a zero-velocity command to stop the robot:

```bash
ros2 topic pub --once /cmd_vel geometry_msgs/msg/Twist '{linear: {x: 0.0}, angular: {z: 0.0}}'
```

Repeat the experiment with `linear.x = 0.0` and `angular.z = 0.5`, then with both nonzero. Restart the simulator between tests if needed.

Verify that the robot behaves as expected:

- Nonzero linear velocity only: straight-line movement.
- Nonzero angular velocity only: rotation in place.
- Nonzero linear and angular velocity: circular movement (approximated by discrete simulation steps).
- Both velocities equal to zero: stationary robot.

Verify the publication frequency using:

```bash
ros2 topic hz /pose
```

The expected publication frequency is approximately 10 Hz.

### Documentation

- Include screenshots of the three movement tests and the `/pose` output.
- Does the robot stop moving when the publisher is terminated? Why or why not? Explain the behavior and how it relates to the ROS 2 publish/subscribe model.
- What could happen if the controller crashes or communication between the controller and the robot is interrupted?

## 3. Implement a command watchdog — Basic

Extend the `RobotSimulator` with a command watchdog that monitors the arrival of velocity commands on `/cmd_vel`.

Implement the following functionality:

- Introduce a command timeout of 0.5 s.
- Add an instance attribute that stores the timestamp of the most recently received velocity command.
- Update the timestamp whenever the `cmd_vel_callback()` is executed.
- At the beginning of each `update_pose()` callback, calculate the elapsed time since the last received velocity command.
- If the elapsed time is greater than or equal to the command timeout, set both `v` and `omega` to zero.
- Generate a warning message when the watchdog stops a moving robot. Avoid repeatedly generating the warning while the robot is stationary.
- Continue updating and publishing the robot's pose even when the robot is stationary.

Use a monotonic clock to measure elapsed time. Python provides the following function for this purpose:

```python
import time

time.monotonic()
```

### Verification

Start the simulator and continuously publish a velocity command at 10 Hz:

```bash
ros2 topic pub -r 10 /cmd_vel geometry_msgs/msg/Twist '{linear: {x: 0.5}, angular: {z: 0.0}}'
```

Observe the robot's pose in another terminal:

```bash
ros2 topic echo /pose
```

Perform the following tests:

1. Publish velocity commands at 10 Hz and verify that the robot moves continuously.
2. Terminate the publisher using `Ctrl+C` and verify that the robot automatically stops.
3. Restart the publisher and verify that the robot resumes movement.
4. Repeat the experiment with a publication frequency of 5 Hz.
5. Repeat the experiment with a publication frequency of 1 Hz and observe the robot's behaviour.

### Documentation

- Include screenshots demonstrating that the robot automatically stops after the publisher is terminated.
- Explain the observed behaviour at publication frequencies of 10 Hz, 5 Hz and 1 Hz.
- What would happen if both velocities were simply reset to zero at the end of every `update_pose()` callback instead of implementing a watchdog? Discuss the implications of different publisher and simulation frequencies.


## 4. Simulate obstacles and implement automatic stopping — Intermediate

In this section, you will extend the mobile robot application with simulated obstacles and automatic stopping. Instead of generating random distance measurements, the distance sensor shall calculate the actual distance between the robot and predefined obstacles.

The robot controller shall evaluate these measurements and automatically stop the robot when it approaches an obstacle.

### 4.1 Define the simulation environment

The simulation environment contains two fixed circular obstacles.

| Obstacle | Centre x [m] | Centre y [m] | Radius [m] |
| --- | ---: | ---: | ---: |
| A | 3.0 | 0.0 | 0.5 |
| B | 2.0 | 3.0 | 0.7 |

For simplicity, the robot is represented by a point. The distance sensor measures the clearance to the nearest obstacle in any direction, independently of the robot's heading.

The maximum measurement range of the sensor is 5.0 m.

Modify the existing file:

```text
src/robot_simulation/robot_simulation/distance_sensor.py
```

Define the maximum range as well as the obstacles as tuples in the constructor of the `DistanceSensor` class.

Each tuple contains the x-coordinate, y-coordinate and radius of an obstacle.

### 4.2 Receive the robot's position

To calculate the distance to an obstacle, the distance sensor needs to know the current position of the robot.

The `robot_simulator` already publishes this information on the `/pose` topic.

Extend the `DistanceSensor` class by creating a subscriber for this topic.

Then implement a corresponding callback called `pose_callback()` storing the robot's x- and y-coordinates in instance attributes.

An attribute `_pose_received` should indicate whether the sensor has already received a valid position from the simulator.

Implement the callback so that it updates the robot's position and sets `_pose_received` to `True` whenever a pose message is received.

The robot's orientation is not required for this simplified distance measurement.

### 4.3 Calculate the distance to an obstacle

The distance between the robot and the centre of a circular obstacle can be calculated using the Euclidean distance.

```text
                         Obstacle
                       .-----------.
                      /             \
 Robot               |       C       |
   R ----------------|-------+       |
                      \             /
                       '-----------'

   |<--- clearance -->|
   |<------ centre distance->|

                     |<- radius ->|
```

For a robot at position `(x, y)` and an obstacle with centre `(cx, cy)` and radius `r`, calculate:

```text
centre_distance = sqrt((x - cx)^2 + (y - cy)^2)

clearance = max(0, centre_distance - r)
```

Subtracting the radius gives the distance to the obstacle's boundary rather than its centre.

The `max()` function ensures that the clearance is never negative. If the robot is located inside an obstacle, the measured clearance is zero.

Python provides the function `math.hypot()` to calculate the Euclidean distance:

```python
centre_distance = math.hypot(
    self._x - cx,
    self._y - cy
)
```

Create a new method in the `DistanceSensor` class:

```python
def calculate_distance(self):
    ...
```

Implement the following algorithm:

1. Initialize a variable `min_distance` with the maximum sensor range.
2. Iterate over all obstacles.
3. Calculate the distance between the robot and the centre of the current obstacle.
4. Calculate the clearance to the obstacle's boundary.
5. Update `min_distance` if the calculated clearance is smaller than the current value.
6. Return the smallest distance.

The returned distance shall always be between 0.0 m and 5.0 m.

### 4.4 Publish the simulated distance

Keep the existing `/distance` publisher using the `Float32` message type.

Change the period of the existing sensor timer to 0.1 s so that the distance is published at a frequency of 10 Hz.

Modify the existing timer callback:

- Check whether a pose message has already been received.
- If no pose has been received, return from the callback without publishing a message.
- Call `calculate_distance()` to determine the current distance.
- Create a `Float32` message containing the calculated distance.
- Publish the message on `/distance`.

Use the following code fragment at the beginning of the timer callback:

```python
if not self._pose_received:
    return
```

This prevents the sensor from publishing measurements based on an unconfirmed robot position.

Ensure that the following dependencies are present in `robot_simulation/package.xml`:

```xml
<depend>geometry_msgs</depend>
<depend>std_msgs</depend>
```

Do not add duplicate dependencies if they already exist.

### 4.5 Verify the distance sensor

Before implementing the automatic controller, verify that the distance sensor works correctly.

- If you modified `package.xml`, rebuild and source the workspace:

- Start the robot simulator and the distance sensor in another terminal

- Observe the published distance measurements in a third terminal:

Perform the following tests:

1. Observe the distance measurement while the robot is stationary at its initial position `(0, 0)`.
2. Calculate the expected initial distance manually and compare it with the published value.
3. Move the robot towards obstacle A using the following command:

```bash
ros2 topic pub -r 10 /cmd_vel geometry_msgs/msg/Twist '{linear: {x: 0.5}, angular: {z: 0.0}}'
```

4. Observe how the distance measurement changes as the robot approaches the obstacle.
5. Terminate the velocity publisher using `Ctrl+C`.
6. Verify that the distance measurement remains constant once the robot has stopped.

At this stage, the distance sensor only measures

### Documentation
- Provide your workspace in a zipped archive. Include the modified `distance_sensor.py` and `robot_simulator.py` files.

- Include screenshots of the distance measurements while the robot is stationary and while it approaches obstacle A.