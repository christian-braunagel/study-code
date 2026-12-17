

## 1. Introduction to RViz2

RViz2 (ROS Visualization) is a 3D visualization tool for ROS 2. It allows you to visualize robot models, sensor data, coordinate frames, robot poses, trajectories, and other information published by ROS 2 nodes.

Unlike a simulator, RViz2 does not simulate the physical behaviour of a robot. Instead, it visualizes data provided by the ROS 2 application.

### 1.1 Start RViz2

Open a new terminal and start RViz2 using the following command:

```bash
ros2 run rviz2 rviz2
```

The RViz2 graphical user interface should open, initially displaying an empty 3D environment with a grid.

### 1.2 Troubleshooting: WSL graphics compatibility

When running ROS 2 under Windows Subsystem for Linux (WSL), RViz2 may fail to initialize its rendering window due to compatibility issues between Qt, OpenGL, and the WSL graphics environment.

A typical error message is:

```text
RenderingAPIException: Invalid parentWindowHandle (wrong server or screen)
```

If you encounter this error, start RViz2 using the following command instead:

```bash
QT_QPA_PLATFORM=xcb QT_XCB_GL_INTEGRATION=xcb_glx ros2 run rviz2 rviz2
```

The two environment variables configure the graphics backend:

- `QT_QPA_PLATFORM=xcb`: Forces Qt to use the X11 window system instead of Wayland.
- `QT_XCB_GL_INTEGRATION=xcb_glx`: Forces Qt to use GLX for OpenGL integration.

These settings apply only to the current command and do not permanently modify your system configuration.

If you want to permanently solve this issue, add the environment variables to your `~/.bashrc` file.

Open the file using:

```bash
nano ~/.bashrc
```

Add the following lines at the end of the file:

```bash
export QT_QPA_PLATFORM=xcb
export QT_XCB_GL_INTEGRATION=xcb_glx
```

Save the file (`Ctrl + O`, followed by `Enter`) and close the editor (`Ctrl + X`).

Reload the Bash configuration to apply the changes to your current terminal session:

```bash
source ~/.bashrc
```

From now on, the environment variables will be set automatically whenever you open a new Bash terminal. You can therefore start RViz2 using the standard command:

```bash
ros2 run rviz2 rviz2
```

**Note:** This configuration also affects other Qt-based applications started from your Bash terminal. Only apply this workaround if you encounter the described compatibility issue.

**Note:** Messages such as `Stereo is NOT SUPPORTED` or a missing `persistent_settings` file during the first startup can generally be ignored, provided that RViz2 opens and renders correctly.




## 5. Implement a reset service — Intermediate

Extend `robot_simulator.py` with a service server named `/reset_position` using `std_srvs/srv/Trigger`. Add `std_srvs` to `robot_simulation/package.xml`.

```python
from std_srvs.srv import Trigger

# Inside __init__:
self.reset_service = self.create_service(
    Trigger, '/reset_position', self.reset_callback)
```

Implement `reset_callback(self, request, response)`. Reset x, y, theta and both velocities to zero, invalidate the previous command timestamp, set `response.success` and `response.message`, and return `response`. The next timer tick shall publish the reset pose.

Stop the controller before testing the reset, otherwise it will immediately command motion again. Move the robot using the CLI, stop the CLI publisher, wait for the watchdog and call:

```bash
ros2 service call /reset_position std_srvs/srv/Trigger '{}'
```

Extend `robot_operator.py` with a service client and a Reset button or keyboard shortcut. Add `std_srvs` to its package dependencies. Use `create_client(Trigger, '/reset_position')` and `call_async(Trigger.Request())`. Check `service_is_ready()` before sending. Use a future completion callback to inspect the response and clear the displayed trajectory on success. Keep spinning while waiting; do not block the GUI.

```mermaid
sequenceDiagram
    participant O as robot_operator
    participant S as robot_simulator
    O->>S: /reset_position request
    S->>S: Reset state and velocities
    S-->>O: success, message
    S-->>O: /pose (0,0,0)
```

### Documentation

- Include before/after screenshots and the service response.
- Explain why a service is appropriate instead of a topic for resetting the robot.
- Explain why `call_async()` is useful for the operator.

## 6. Define a custom navigation action — Advanced

The navigation operation requires a target, progress feedback and a final result. Create a separate interface package. The existing Python packages remain `ament_python`; interface generation uses `ament_cmake`.

```bash
cd ~/mobile_robot_ws/src
ros2 pkg create robot_interfaces --build-type ament_cmake --license Apache-2.0
mkdir -p robot_interfaces/action
```

Create `src/robot_interfaces/action/Navigate.action` with the following contract. The three sections describe the goal, result and feedback respectively.

```text
float64 target_x
float64 target_y
---
bool success
string message
---
float64 remaining_distance
float64 current_x
float64 current_y
```

Add the following to the generated `robot_interfaces/package.xml` (keep existing metadata and build type):

```xml
<buildtool_depend>rosidl_default_generators</buildtool_depend>
<exec_depend>rosidl_default_runtime</exec_depend>
<depend>action_msgs</depend>
<member_of_group>rosidl_interface_packages</member_of_group>
```

In `robot_interfaces/CMakeLists.txt`, before `ament_package()`, add:

```cmake
find_package(rosidl_default_generators REQUIRED)
rosidl_generate_interfaces(${PROJECT_NAME}
  "action/Navigate.action"
)
ament_export_dependencies(rosidl_default_runtime)
```

Add `<depend>robot_interfaces</depend>` to `robot_control/package.xml`. Rebuild from the workspace root in a fresh underlay-only terminal and source the overlay in execution terminals. Verify:

```bash
ros2 interface show robot_interfaces/action/Navigate
python3 -c 'from robot_interfaces.action import Navigate; print(Navigate.Goal())'
```

### Documentation

- Explain the three sections of the action definition and why feedback is needed.
- Include the interface inspection output.
- Explain why the interface package uses a different build type from the Python nodes.

## 7. Implement autonomous navigation — Advanced

Extend `robot_controller.py` with an action server `/navigate` using `robot_interfaces/action/Navigate`. Subscribe to `/pose` and store the latest pose and reception time. Replace the automatic forward-driving behavior of Section 4: the controller must remain stationary when no navigation goal is active.

### 7.1 Calculate movement commands

For a goal `(gx, gy)`, calculate:

```text
dx = gx - x
dy = gy - y
remaining = hypot(dx, dy)
desired_heading = atan2(dy, dx)
heading_error = atan2(sin(desired_heading - theta), cos(desired_heading - theta))
```

Use a simple rotate-then-drive controller. If the heading error exceeds 0.15 rad, rotate in place with angular velocity proportional to the error, limited to +/-1.0 rad/s. Otherwise move forward at `min(0.5, remaining)` m/s and apply the same bounded angular correction. Stop when remaining distance is at most 0.1 m. Stop and abort the goal if pose or distance data is missing/stale (>0.5 s), or clearance is below 1.0 m. No path planning around obstacles is required.

```mermaid
flowchart TD
    A[Active goal] --> B{Sensor and pose valid?}
    B -->|No| X[Stop and abort]
    B -->|Yes| C{Obstacle too close?}
    C -->|Yes| X
    C -->|No| D{Target reached?}
    D -->|Yes| E[Stop and succeed]
    D -->|No| F{Heading aligned?}
    F -->|No| G[Rotate in place]
    F -->|Yes| H[Drive and correct heading]
    G --> I[Publish feedback]
    H --> I
    I --> A
```

### 7.2 Implement the action server

Use the following API scaffolding inside your controller. Consult the Lyrical action tutorial for the callback signatures and executor setup.

```python
from rclpy.action import ActionServer, GoalResponse, CancelResponse
from rclpy.callback_groups import ReentrantCallbackGroup
from rclpy.executors import MultiThreadedExecutor
from robot_interfaces.action import Navigate

# Inside __init__:
self.action_group = ReentrantCallbackGroup()
self.action_server = ActionServer(
    self, Navigate, '/navigate',
    execute_callback=self.execute_callback,
    goal_callback=self.goal_callback,
    cancel_callback=self.cancel_callback,
    callback_group=self.action_group)
```

- Accept only finite coordinates within the displayed area ([-6, 6] m on each axis). Reject a second goal while one is reserved or active. Protect the reservation and shared state with `threading.Lock` because callbacks can run concurrently.
- Accept cancellation using `CancelResponse.ACCEPT`.
- In `execute_callback(self, goal_handle)`, implement a loop at approximately 10 Hz. Read a consistent snapshot of pose and distance under the lock, then release the lock before calculating or sleeping. Check `goal_handle.is_cancel_requested` on every iteration. Publish feedback using `Navigate.Feedback()` and `goal_handle.publish_feedback(feedback)`.
- Use `goal_handle.succeed()`, `goal_handle.abort()` or `goal_handle.canceled()` exactly once for the corresponding terminal state. Return a populated `Navigate.Result()` with `success` and `message`. Add a 60 s timeout. Always publish zero velocity on completion and release the goal reservation in cleanup. If the ROS context is already shut down, rely on the simulator watchdog rather than publishing to a destroyed context.
- Remove or cancel the old control timer so that it cannot overwrite navigation commands. The action loop is now the sole source of controller velocity commands.
- Use a `MultiThreadedExecutor(num_threads=3)` in `main()` instead of `rclpy.spin(node)`: add the node, spin the executor, and shut it down before destroying the node. Keep pose/distance subscriptions in the default callback group; the action server uses its separate reentrant group. Ensure the action loop checks `rclpy.ok()` so shutdown can terminate it. A short `time.sleep(0.1)` in the action execution thread is acceptable here, but never hold a lock while sleeping.

Test with the operator in visualization-only mode. Reset between scenarios while no goal is active. Start all four nodes and send a goal:

```bash
ros2 action send_goal /navigate robot_interfaces/action/Navigate '{target_x: 0.0, target_y: 2.0}' --feedback
```

Test a blocked goal `(4.0, 0.0)` from the origin, an invalid goal `(10.0, 0.0)` and a second concurrent goal. Cancellation will be tested with the operator in Section 8. Do not reset the simulator during active navigation.

### Documentation

- Include the feedback and final result of a successful and an aborted goal, and screenshots of both trajectories.
- Explain why the action needs an executor capable of processing subscriptions and cancellation while the execution callback is running.
- Explain how you prevent simultaneous goals from commanding conflicting velocities.

## 8. Implement the action client and parameters — Advanced

### 8.1 Extend the operator

Add an `ActionClient` to `robot_operator.py`:

```python
from rclpy.action import ActionClient
from robot_interfaces.action import Navigate

# Inside __init__:
self.navigation_client = ActionClient(self, Navigate, '/navigate')
```

Allow the user to select a target by clicking inside the plot. Display it as a distinct marker. Add a Navigate button (or keyboard shortcut) that sends the selected target, and a Cancel button that cancels the active goal. Disable Navigate while a goal request or goal is active, and disable Reset until the action has finished. Manual velocity publication must remain disabled while the controller is running.

Use `server_is_ready()`, `send_goal_async(goal, feedback_callback=...)`, the returned goal handle's `accepted` property, `get_result_async()` and `cancel_goal_async()`. Process the futures using completion callbacks while the GUI loop continues spinning. A cancellation request is not a final result; wait for the action result before enabling another goal. Show current coordinates, remaining distance and navigation state (idle, pending, navigating, canceling, succeeded, aborted or canceled) in the plot. Inspect the returned action status as well as the custom result.

```text
+--------------------------------------------------+
| Mobile Robot Operator    State: NAVIGATING       |
|  y                                               |
|  ^         B (obstacle)                          |
|  |          ( O )      X target                  |
|  |       . . . . R -->                           |
|  |    .                    ( O ) A               |
|  +---S--------------------------------------> x  |
| Position: (0.8, 1.2)    Remaining: 1.4 m          |
| Clearance: 2.1 m                                 |
| [ Navigate ]     [ Cancel ]      [ Reset ]       |
+--------------------------------------------------+
```

This is a conceptual layout, not a required pixel-perfect design. Use Matplotlib widgets or equivalent controls. In terminal-only mode, use a grid and nonblocking input or separate command-line client invocations.

### 8.2 Make the controller configurable

Replace hardcoded control values in `robot_controller.py` with declared ROS parameters:

| Parameter | Default | Valid range |
| --- | ---: | --- |
| `max_linear_speed` | 0.5 | (0, 1.0] m/s |
| `max_angular_speed` | 1.0 | (0, 2.0] rad/s |
| `obstacle_threshold` | 1.0 | [0.2, 2.0] m |
| `goal_tolerance` | 0.1 | [0.05, 0.3] m |

Use `declare_parameter()` and `get_parameter(name).value`. Read the current values during navigation, not just at startup. Register `add_on_set_parameters_callback()` and return `rcl_interfaces/msg/SetParametersResult` (Python import `from rcl_interfaces.msg import SetParametersResult`) to reject invalid values; add `rcl_interfaces` to the package dependencies. Check all proposed values before accepting the update.

Test the following while the controller is running:

```bash
ros2 param set /robot_controller max_linear_speed 0.2
ros2 param set /robot_controller max_linear_speed -1.0
```

### Documentation

- Include a screenshot of the operator during navigation and after cancellation. Verify that the pose stops changing after cancellation.
- Compare travel times for the same unobstructed goal with maximum speeds of 0.2 and 0.5 m/s.
- Document the rejected parameter update and explain the benefit of runtime configuration.

## 9. Integrate and verify the complete application — Integration

Create `src/robot_control/launch/mobile_robot.launch.py` so that the complete application starts with one command. This is a new API; the following is a minimal pattern to extend:

```python
from launch import LaunchDescription
from launch_ros.actions import Node


def generate_launch_description():
    return LaunchDescription([
        Node(package='robot_simulation', executable='robot_simulator',
             output='screen'),
        # TODO: add distance_sensor, robot_controller and robot_operator
    ])
```

Install the launch file by adding `('share/' + package_name + '/launch', ['launch/mobile_robot.launch.py'])` to the existing `data_files` list in `robot_control/setup.py`. Declare runtime dependencies on `launch`, `launch_ros` and `robot_simulation` in `robot_control/package.xml`. Rebuild and source the workspace. Stop all previously started nodes and run:

```bash
ros2 launch robot_control mobile_robot.launch.py
```

Your final source structure should contain at least the following (generated metadata and test directories are omitted for readability):

```text
mobile_robot_ws/src/
├── robot_simulation/
│   ├── package.xml
│   ├── setup.py
│   └── robot_simulation/
│       ├── distance_sensor.py
│       └── robot_simulator.py
├── robot_control/
│   ├── package.xml
│   ├── setup.py
│   ├── launch/mobile_robot.launch.py
│   └── robot_control/
│       ├── robot_controller.py
│       └── robot_operator.py
└── robot_interfaces/
    ├── package.xml
    ├── CMakeLists.txt
    └── action/Navigate.action
```

```mermaid
flowchart LR
    subgraph SIM[robot_simulation]
        S[robot_simulator]
        D[distance_sensor]
    end
    subgraph CTRL[robot_control]
        C[robot_controller]
        O[robot_operator]
    end
    S --> P([/pose]) --> D
    P --> C
    P --> O
    D --> R([/distance]) --> C
    R --> O
    C --> V([/cmd_vel]) --> S
    O <-->|/navigate action| C
    O <-->|/reset_position service| S
```

The diagram is a logical communication overview; `rqt_graph` primarily shows topics and may not display service/action relationships in this form.

Run the following acceptance tests. Reset between tests with no active goal. Record actual results, not just expected results.

| Test | Procedure | Expected result |
| --- | --- | --- |
| T1 | Start via launch | Four nodes start; robot stationary at origin |
| T2 | Navigate to (0, 2) | Robot rotates, moves and succeeds within tolerance |
| T3 | Navigate to (4, 0) | Robot stops before obstacle A; goal aborts |
| T4 | Navigate to (-4, 0), cancel while moving | Canceled result; robot stops |
| T5 | Reset after a completed goal | Pose returns to origin; trajectory cleared |
| T6 | Send goal (10, 0) | Goal rejected |
| T7 | Send second goal during active navigation | Second goal rejected |
| T8 | Stop sensor during navigation (run nodes separately for this test) | Stale-data stop and aborted goal |
| T9 | Set invalid speed parameter | Update rejected; previous value retained |
| T10 | Stop controller while moving (run nodes separately) | Simulator watchdog stops robot |

### Documentation

- Include the completed acceptance test table with pass/fail, actual results and evidence.
- Include a screenshot of the final operator interface and the active topic graph in `rqt_graph`.
- Explain how the separation between simulation and control would help replace the simulator with real hardware.
- Submit the source packages (including metadata and launch files) and your documentation. Do not submit generated `build/`, `install/` or `log/` directories.

