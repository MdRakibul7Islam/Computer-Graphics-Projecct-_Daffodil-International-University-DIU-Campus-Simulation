Here is a professional, comprehensive `README.md` file tailored for a GitHub repository or academic submission. It focuses on the technical implementation, simulation logic, and features of the provided source code.

-----

# Daffodil International University (DIU) Campus Simulation

  

## 📖 Project Overview

[cite_start]This project is a 2D Computer Graphics simulation of the **Daffodil International University (DIU)** campus environment[cite: 1174]. Developed using **C++** and the **OpenGL (FreeGLUT)** library, the application renders a living, breathing scene featuring a dynamic day-night cycle, autonomous character navigation, and procedural environmental animations.

The simulation acts as a graphical representation of campus life, incorporating elements such as student transportation, pedestrian movement, and localized weather effects.

-----

## ✨ Key Features

### 1\. Dynamic Atmosphere & Lighting

  * **Day/Night Cycle:** Implements a continuous solar and lunar cycle driven by trigonometric algorithms (`sunAngle`). [cite_start]As the sun sets, the sky transitions color, and a darkness overlay is applied using `glBlendFunc` to simulate night[cite: 1174].
  * [cite_start]**Adaptive Lighting:** Building windows automatically illuminate during the night phase, while street visibility adjusts dynamically based on the time of day[cite: 1174].

### 2\. Environmental Physics

  * [cite_start]**Wind Simulation:** A global `windTime` variable drives the swaying motion of trees and the flags[cite: 1174].
  * [cite_start]**Fluid Dynamics:** The lake surface renders animated waves calculated via sine functions to interact with floating boats[cite: 1174].
  * [cite_start]**Procedural Sky:** Clouds drift continuously across the horizon, and a flock of birds flies with synchronized wing-flapping animations[cite: 1174].

### 3\. Autonomous Agents

  * **Pedestrian System:** Students (implemented via the `Person` struct) autonomously navigate the sidewalk, reversing direction upon reaching scene boundaries. [cite_start]Their walking animation utilizes sine waves for realistic leg phasing[cite: 1174].
  * **Vehicular Traffic:**
      * [cite_start]**Buses:** Two distinct buses ("Student Bus" and "DIU Bus") traverse the road in opposing directions[cite: 1174].
      * [cite_start]**Cyclist:** A bicycle rider follows a designated safe path in front of the main building, featuring animated wheel rotation tied to movement speed[cite: 1174].

### 4\. Custom Rendering Engine

  * [cite_start]**Bitmap Font Rendering:** A custom `drawText` function utilizes a `std::map<char, vector<vector<int>>>` to render pixel-perfect alphanumeric characters for signage and bus labels[cite: 1174].
  * [cite_start]**Detailed Geometry:** Characters are rendered with visible facial features (eyes, mouths) and distinct clothing colors[cite: 1174].

-----

## 🛠️ Technical Implementation

### Core Dependencies

The project relies on standard C++ libraries and the OpenGL Utility Toolkit.

  * [cite_start]**Graphics Library:** `GL/freeglut.h` [cite: 1174]
  * [cite_start]**Math:** `cmath` (for `sin`, `cos`, `PI`) [cite: 1174]
  * [cite_start]**Containers:** `std::vector` (for managing entity collections), `std::map` (for font data) [cite: 1174]

### Animation Logic

The simulation uses a frame-independent timer to update the state of the world:

  * [cite_start]**Global Timer:** `glutTimerFunc` triggers every \~16ms (approx. 60 FPS)[cite: 1174].
  * **State Management:**
      * [cite_start]**Rotation:** `wheelPhase = time * 12.0f` handles bicycle mechanics[cite: 1174].
      * [cite_start]**Oscillation:** `sin(phase) * 0.3f` manages pedestrian leg movement[cite: 1174].
      * [cite_start]**Translation:** Directional vectors manage bus and cloud positions, resetting coordinates when objects exit the viewport[cite: 1174].

-----

## 🚀 Build & Run Instructions

### Prerequisites

Ensure your development environment is set up with a C++ compiler (GCC/MinGW) and the FreeGLUT development libraries.

### Compiling on Windows (MinGW)

```bash
g++ project1.cpp -o diu_campus -lfreeglut -lopengl32 -lglu32
./diu_campus
```

### Compiling on Linux (Ubuntu/Debian)

1.  **Install Dependencies:**
    ```bash
    sudo apt-get update
    sudo apt-get install freeglut3-dev
    ```
2.  **Compile:**
    ```bash
    g++ project1.cpp -o diu_campus -lGL -lGLU -lglut
    ```
3.  **Run:**
    ```bash
    ./diu_campus
    ```

-----

## 🎮 Simulation Controls

The simulation is designed as an autonomous viewing experience.

  * **Start:** Run the executable to launch the window.
  * [cite_start]**Viewport:** The scene uses an Orthographic projection (`glOrtho`) with a coordinate system ranging from `-1.0` to `1.0`[cite: 1174].
  * **Exit:** Close the window to terminate the application.

-----

## 📂 Code Structure

  * **`display()`**: The primary rendering loop. [cite_start]Orchestrates the drawing order (Background -\> Midground -\> Foreground) to ensure correct depth perception[cite: 1174].
  * [cite_start]**`initCharMap()`**: Initializes the 5x7 grid bitmaps for custom text rendering[cite: 1174].
  * [cite_start]**`drawPerson()`**: Handles hierarchical modeling for character animation, including limb rotation and facial detail[cite: 1174].
  * [cite_start]**`timer()`**: The heartbeat of the simulation, updating physics variables (`windTime`, `sunAngle`, object positions)[cite: 1174].

-----

**Project Type:** Computer Graphics (OpenGL)
**Subject:** Campus Simulation
**License:** Open Source