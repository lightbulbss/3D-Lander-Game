**Lunar Lander 3D Simulation**

A real-time 3D lunar lander simulation focused on realistic physics, precision controls, and efficient collision detection over uneven terrain.
Preview Video: https://youtu.be/jcu79BlzSbA

**Features**

Physics-based flight: Simulates lunar gravity, momentum, and thrust-based navigation

Custom 3D physics engine: Velocity integration for smooth, realistic motion

Accurate collisions: Octree-based spatial partitioning for fast collision detection

Uneven terrain interaction: Ray–plane intersection for precise lander–terrain physics

Real-time rendering: Dynamic lighting and custom shaders


**Tech Stack**

openFrameworks – Application structure, input handling, high-level rendering 

OpenGL – Custom shaders, vertex buffers (VBOs), real-time lighting

GLM – Vector/matrix math and geometric calculations


**Controls**

Thrust and rotation controls for precise landing (see source/config for key bindings)

**Build & Run**

Install openFrameworks

Clone this repository into the apps directory

Open the project in your IDE or build via openFrameworks tooling

Run the application


**Project Goals**

Explore real-time physics simulation in 3D

Practice low-level graphics programming with OpenGL

Optimize collision detection using spatial data structures
