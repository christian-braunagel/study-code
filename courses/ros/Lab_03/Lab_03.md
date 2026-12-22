# Lab 3 — Launch files and robot visualization

Extend the mobile robot application from Lab 2 with automated startup and graphical visualization in RViz. You will visualize the robot pose, simulated obstacles and driven trajectory, and integrate the visualization into the launch configuration.

Complete the [ROS 2 Setup Guide](../setup_guide_ros2.md) and Lab 2 before starting. Continue working in `~/mobile_robot_ws`.

In every section, document your answers in a Markdown file or other fitting format. Include screenshots, relevant code excerpts and observed test results when requested.

Use the [ROS 2 Lyrical documentation](https://docs.ros.org/en/lyrical/) when needed.

## 1. Reproduce the lecture demo

The objective of this section is to bring your mobile robot application to the same state as the live demo. At the end, all three existing nodes shall start from a single launch file and the robot pose shall be visible in RViz.

### 1.1 Verify the starting point

Your workspace shall contain the following registered executables:

| Package | Executable |
| --- | --- |
| `robot_simulation` | `robot_simulator` |
| `robot_simulation` | `distance_sensor` |
| `robot_control` | `robot_controller` |

Build in a fresh terminal with only the ROS underlay sourced:

```bash
source /opt/ros/lyrical/setup.bash
cd ~/mobile_robot_ws
colcon build --symlink-install
source install/setup.bash
```

In every new execution terminal, activate the overlay:

```bash
source ~/mobile_robot_ws/install/setup.bash
```

Document the command and the output that verifies the existence of the three executables.

### 1.2 Create a launch file

Create the directory `launch` within the `robot_simulation` package and add the following file:

```text
src/robot_simulation/launch/mobile_robot.launch.py
```

Import `LaunchDescription` from `launch` and `Node` from `launch_ros.actions`. Note that this `Node` represents a launch action, not the base class used to implement your Python nodes.

Implement the predefined entry point `generate_launch_description()`. Return a `LaunchDescription` containing one `Node` action for each of the three executables. Use the package and executable names from Section 1.1, assign the corresponding node names and set `output='screen'`.

Use the following fragment as a starting point:

```python
def generate_launch_description():
    return LaunchDescription([
        Node(
            package='robot_simulation',
            executable='robot_simulator',
            name='robot_simulator',
            output='screen',
        ),
        # Add the remaining nodes here.
    ])
```

Extend the existing `robot_simulation/setup.py` with the following imports:

```python
import os
from glob import glob
```

Add the following entry to the existing `data_files` list. Keep all existing entries.

```python
(os.path.join('share', package_name, 'launch'), glob('launch/*.launch.py')),
```

Add the following runtime dependencies to `robot_simulation/package.xml` if they are not already present:

```xml
<exec_depend>launch</exec_depend>
<exec_depend>launch_ros</exec_depend>
<exec_depend>ros2launch</exec_depend>
<exec_depend>robot_control</exec_depend>
```

Rebuild and source the workspace, then start the application:

```bash
cd ~/mobile_robot_ws
colcon build --symlink-install
source install/setup.bash
ros2 launch robot_simulation mobile_robot.launch.py
```

Document the command and the output that verifies the launch process has started successfully. The three nodes should print their startup messages to the terminal.

### 1.3 Start RViz and explore its user interface

RViz2 (ROS Visualization) is a 3D visualization tool for ROS 2. It allows you to visualize robot models, sensor data, coordinate frames, robot poses, trajectories, and other information published by ROS 2 nodes.

Unlike a simulator, RViz2 does not simulate the physical behaviour of a robot. Instead, it visualizes data provided by the ROS 2 application.

### Start RViz2

Open a new terminal and start RViz2 using the following command:

```bash
ros2 run rviz2 rviz2
```

The RViz2 graphical user interface should open, initially displaying an empty 3D environment with a grid.

### Troubleshooting: WSL graphics compatibility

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

### Explore the RViz2 user interface

Explore the Displays, Views, 3D View and Time panels. Enable and disable the Grid display, move the camera and select the TopDownOrtho view.

Start the mobile robot launch file again. Click Add in the Displays panel and inspect the available displays under By topic. Compare the supported message types with the current `/pose` message type:

```bash
ros2 topic type /pose
ros2 interface show geometry_msgs/msg/Pose
ros2 interface show geometry_msgs/msg/PoseStamped
```

Explain why the existing `Pose` message cannot directly be visualized using the Pose display. Stop the launch process before modifying the nodes.

### 1.4 Adapt the robot pose message

Modify `src/robot_simulation/robot_simulation/robot_simulator.py` (or the file registered as your simulator executable).

Replace `Pose` with `PoseStamped` in the import, publisher and message creation. Keep the topic name `/pose` and the publication frequency of 10 Hz.

A `PoseStamped` message contains a header and a nested `Pose`. Set the header timestamp to the current ROS time and the frame ID to `world`:

```python
pose_msg.header.stamp = self.get_clock().now().to_msg()
pose_msg.header.frame_id = 'world'
```

Adapt the position and orientation assignments to the nested structure, e.g. `pose_msg.pose.position.x`. Keep the planar position and quaternion conversion from Lab 2.

Do not change the kinematic equations or watchdog.

Modify `distance_sensor.py` accordingly: import `PoseStamped`, change the `/pose` subscription type and access the position using `msg.pose.position.x` and `msg.pose.position.y`. Preserve `_pose_received` and the existing distance calculation. Adapt any other `/pose` subscribers in your workspace as well.

Rebuild and source, then launch the application. Inspect the header and nested pose using `ros2 topic echo /pose`. Verify that `/distance` still publishes approximately 10 measurements per second and initially reports 2.5 m.

### 1.5 Visualize and verify the robot pose

In RViz, set Displays → Global Options → Fixed Frame to `world`. Add a Pose display and set its Topic to `/pose`. Select Arrow or Axes as the shape.

For controlled motion tests, ensure that only one node or CLI publisher sends commands to `/cmd_vel`. Inspect publishers using `ros2 topic info /cmd_vel --verbose`. If the controller publishes velocity commands, stop the full launch and start only the simulator and distance sensor in separate terminals for these tests.

Publish the following command in another terminal:

```bash
ros2 topic pub -r 10 /cmd_vel geometry_msgs/msg/Twist '{linear: {x: 0.5}, angular: {z: 0.3}}'
```

Observe the circular movement. Stop the publisher with `Ctrl+C` and verify that the watchdog stops the robot.

### Documentation

- Include screenshots of the running application node and the robot pose in RViz.
- Explain the purpose of `generate_launch_description()`, `header.stamp` and `header.frame_id`.
- Explain why the distance sensor subscription had to be adapted and verify that the distance measurements still work.
- Explain how the quaternion changes during rotation in place.

## 2. Visualize the simulated obstacles

In Lab 2, the obstacles existed only as mathematical objects inside the distance sensor. Extend the existing node to publish their geometry so that RViz can display the simulation environment.

| Obstacle | Centre x [m] | Centre y [m] | Radius [m] |
| --- | ---: | ---: | ---: |
| A | 3.0 | 0.0 | 0.5 |
| B | 2.0 | 3.0 | 0.7 |

### 2.1 Inspect the message types

```bash
ros2 interface show visualization_msgs/msg/Marker
ros2 interface show visualization_msgs/msg/MarkerArray
```

A `MarkerArray` contains a list of individual markers. Each marker defines a geometric object and its visual properties.

### 2.2 Publish the obstacles

Extend `DistanceSensor` with a publisher on `/obstacles` using `MarkerArray`. Add `visualization_msgs` as a dependency in `robot_simulation/package.xml`.

Implement a method `publish_obstacles()` that creates a marker for each existing obstacle tuple. Do not duplicate the obstacle coordinates or radii in a separate data structure.

Use the following marker properties:

| Attribute | Required value or purpose |
| --- | --- |
| `header.frame_id` | `world` |
| `header.stamp` | Current ROS time |
| `ns` | `obstacles` |
| `id` | Unique integer for each obstacle, stable across publications |
| `type` | `Marker.CYLINDER` |
| `action` | `Marker.ADD` |
| `pose.position` | Obstacle centre; z = 0.1 m |
| `pose.orientation.w` | 1.0 (identity rotation; other components zero) |
| `scale.x`, `scale.y` | Obstacle diameter, not radius |
| `scale.z` | 0.2 m |
| `color` | Red, with alpha greater than zero; RGBA values between 0 and 1 |

Append each marker to the `markers` list of the `MarkerArray` and publish the array. Call the method periodically, for example in the existing sensor timer before the early return for a missing pose. Static obstacle visualization must not depend on receiving a robot pose.

### 2.3 Verify the visualization

Rebuild, source and launch. Add a MarkerArray display in RViz and select `/obstacles`. Keep the Fixed Frame set to `world`.

Verify that both obstacles are visible at the correct positions and have diameters of 1.0 m and 1.4 m. Move the robot and verify that the obstacles remain stationary. Close and reopen RViz while the application is running; the obstacles shall reappear after adding the display.

### Documentation

- Include a screenshot showing the robot and both obstacles in the top-down view.
- Explain why stable marker IDs are necessary and why the scale uses the diameter.
- Explain why the obstacles remain stationary even when the robot moves.

## 3. Visualize the robot trajectory

Create a new node that records the driven trajectory independently of the simulator.

```mermaid
flowchart LR
    S[robot_simulator] -->|PoseStamped| P([/pose])
    P --> T[trajectory_tracker]
    T -->|Path| R([/robot_path])
    R --> V[RViz]
```

### 3.1 Implement the trajectory tracker

Create `src/robot_simulation/robot_simulation/trajectory_tracker.py` and implement a `TrajectoryTracker` class derived from `Node`. Use the initialization and shutdown pattern from Lab 2.

Inspect the message definition:

```bash
ros2 interface show nav_msgs/msg/Path
```

- Subscribe to `/pose` using `PoseStamped`.
- Create a publisher on `/robot_path` using `Path`.
- Store received poses in a list, in chronological order.
- Limit the list to the most recent 500 poses by removing the oldest entries when necessary.
- In the subscription callback, create a `Path` message, set its header to the incoming pose header and assign the stored poses to its `poses` field. Publish the message.
- Ensure that all stored poses are expressed in `world`. Do not merely relabel poses from other coordinate frames.

Add `nav_msgs` to `package.xml`, register the executable in `setup.py` and add a corresponding Node action to `mobile_robot.launch.py`.

### 3.2 Verify the trajectory

Rebuild, source and launch. Add a Path display in RViz and select `/robot_path`. Choose a colour that differs from the obstacle markers.

Drive the robot along a straight line and then along a circular path. Use the single-command-publisher procedure from Section 1.5; if necessary, start the trajectory tracker separately together with the simulator and sensor.

Verify that the path follows the robot's movement, remains visible when the robot stops and contains no more than 500 poses. At 10 Hz this corresponds to approximately 50 seconds of pose history. Restart the tracker and verify that the old trajectory is cleared.

### Documentation

- Include a screenshot of the robot, obstacles and driven trajectory.
- Explain why a separate node is useful and why limiting the history is necessary.
- Explain the difference between `PoseStamped` and `Path`.

## 4. Automate the startup of RViz — Integration

The complete application, including its configured visualization, shall be started using a single command.

### 4.1 Save the RViz configuration

Configure the Grid, Pose, MarkerArray and Path displays and select a suitable top-down view. Use `world` as the Fixed Frame.

Create a `config` directory in the `robot_simulation` package. In RViz, use File → Save Config As to save the configuration to:

```text
src/robot_simulation/config/mobile_robot.rviz
```

This file stores the display configuration; it is not the RViz `persistent_settings` file.

### 4.2 Extend the package and launch file

Add an entry to the existing `data_files` list in `setup.py` to install the `.rviz` file into `share/robot_simulation/config`. Add runtime dependencies on `rviz2` and `ament_index_python` to `package.xml`.

In the launch file, import `get_package_share_directory` from `ament_index_python.packages` and use `os.path.join()` to construct the path to the installed configuration file. Do not use an absolute path to your personal home directory.

Add the following Node action to the launch description:

```python
Node(
    package='rviz2',
    executable='rviz2',
    name='rviz2',
    arguments=['-d', rviz_config_path],
    output='screen',
),
```

If you require the WSL compatibility settings, ensure they are active in the shell from which you start the launch file.

### 4.3 Integration test

Close RViz and stop all manually started nodes. Rebuild and source the workspace, then execute:

```bash
ros2 launch robot_simulation mobile_robot.launch.py
```

Verify that the four application nodes and RViz start, all displays are configured automatically, and the robot pose, obstacles and path are visible. Verify that `/distance` still works. Stop the launch process and verify that all launched processes terminate.

### Documentation

- Include a screenshot of the complete visualization and the final `rqt_graph`.
- Explain why the configuration file must be installed and why the package share directory is used.
- Provide your workspace as a zipped archive containing the `src` directory, including launch and RViz configuration files. Exclude generated `build`, `install` and `log` directories.
