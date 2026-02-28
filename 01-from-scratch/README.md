# From Scratch

Building 3D CAD visualization from an idea to a rendered model on screen.

## Prerequisites

You need the following installed and configured:

- **OpenCascade** 7.6+ (must be built from source or installed separately)
- **Qt** 5.15+ or 6.x
- **CMake** 3.15+
- **C++17** compiler

Adjust paths to OpenCascade and Qt in CMakeLists.txt for your system.

## Episodes

| # | Topic | Video | Code |
|---|-------|-------|------|
| 1 | CAD Model Triangulation | [YouTube](https://youtu.be/O4eI0UdHZBQ) | [01-triangulation](./01-triangulation/) |
| 2 | Model Rendering in Qt | [YouTube](https://youtu.be/97R_SklZhu0) | [02-opengl-rendering](./02-opengl-rendering/) |
| 3 | Centering and Rotation | [YouTube](https://youtu.be/FiEiXHMQk68) | [03-centering-rotation](./03-centering-rotation/) |
| 4 | Adding Lighting with Shaders | [YouTube](https://youtu.be/gktgpwcbHy8) | [04-lighting-shaders](./04-lighting-shaders/) |
| 5 | Boolean Operations | [YouTube](https://youtu.be/vkfF0zIc7rk) | [05-boolean-operations](./05-boolean-operations/) |
| 6 | Coming soon | — | — |

## What You'll see

- Setting up C++/Qt project with OpenCascade
- Creating solid geometry from mathematical primitives
- Tessellating models into vertices and triangles
- OpenGL rendering pipeline
- Shaders and lighting
- Camera control and model transformations
- Boolean operations with OpenCascade