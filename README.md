# 2D Kinematic Prosthetic Limb Simulator

An interactive 2D planar prosthetic limb simulator built in **C++11** with **Raylib**. The application models hip and knee forward kinematics in real time, validates joint range-of-motion (ROM) and limb dimensions with diagnostic error reporting, and renders a stylized prosthetic leg with interactive sliders.

## Features

- **2-DOF Forward Kinematics:** Computes knee and foot `(x, y)` coordinates in centimeters relative to the hip anchor from thigh length, shin length, hip angle, and knee angle.
- **Interactive Controls:** Real-time mouse-draggable sliders for:
  - Thigh Length (`-20.0` to `80.0` cm)
  - Shin Length (`-20.0` to `80.0` cm)
  - Hip Angle (`-110.0°` to `65.0°`)
  - Knee Angle (`-20.0°` to `160.0°`)
- **Validation & Diagnostic Readouts:**
  - **ROM Safety Checks:** Flags `Hip < -90°`, `Hip > 45°`, `Knee < 0°` (hyperextension), and `Knee > 140°` (over-flexion).
  - **Dimension Checks:** Validates finite, positive segment lengths (`0 < length <= 60 cm`).
  - **Reachability Method:** Includes an `is_point_reachable` check on the `Limb` class.
- **Stylized Prosthetic Visualization:**
  - Rotating 4-point cyan hip socket outline anchored to the thigh angle.
  - Thigh strut, slender light-gray shin pylon, and top/bottom connector collars.
  - Orthogonal foot blade locked perpendicular to the shin axis at all angles.
  - Dynamic yellow joint angle arcs (`DrawRing`) tracking hip and knee rotation.

## Project Structure

- `limb.h` — `Limb` class declaration, `ErrorCode` enum, `Point2D` struct, and coordinate helper prototype.
- `limb.cpp` — Forward kinematics, validation logic, coordinate conversion, and Raylib rendering for the prosthetic limb and angle arcs.
- `main.cpp` — Window setup, main render loop, slider UI/input handling, status readouts, and joint labels.

## Build & Run

### Prerequisites
- A C++11-compatible compiler (`g++` or `clang++`)
- [Raylib](https://www.raylib.com/) installed on your system

### Compile (Linux / macOS / MSYS2)
```bash
g++ -std=c++11 main.cpp limb.cpp -o limb_simulator -lraylib -lm -lpthread -ldl
./limb_simulator
