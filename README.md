# TEngine

TEngine is a custom game engine built from scratch in C++ and OpenGL, focused on real-time rendering, physics simulation, and engine architecture.

TEngine is being developed alongside **Turbulent**, a long-term personal game project that will drive the development of both engine and gameplay systems.

Developed by [Dylan Kauffman](https://github.com/Ljuvay), Clemson University CS '27.

## Project Status

**December 2026**

TEngine is a rewrite of the [original TEngine](https://github.com/Ljuvay/TEngine-Legacy), with an emphasis on modularity, extensibility, and experimentation with modern graphics techniques.

The current goal is to establish a playable environment with basic physics, first-person movement, and dynamic weather effects.

## Motivation

I wanted to learn graphics programming to understand what was happening behind the scenes in the games I grew up playing. What began with learning OpenGL turned into a much deeper interest in rendering, simulation, and game development.

I hope to create immersive experiences through graphics, sound, and atmosphere. TEngine is my playground for experimenting with these ideas and learning along the way.

## Gallery

*Screenshots and demonstrations coming soon.*

## Current Features

- Forward rendering pipeline
- Scene management
- Asset management
- Material system
- Configurable shader uniforms and texture bindings
- Mesh and model abstractions
- ImGui runtime debugging and scene controls
- Camera and input abstraction
- Logging system

## Development Updates

### December 2026

- Established the TEngine rewrite and archived the original engine.
- Established the foundations for rendering, asset management, materials, and scene editing.
- Began development toward a playable environment with physics and weather systems.

## Roadmap

### Core Engine

- [x] Scene management
- [x] Asset management
- [x] Material system
- [x] ImGui integration
- [ ] Interactive scene editor
- [ ] Object instancing
- [ ] Improved debugging tools

### Physics and Gameplay

- [ ] Basic physics solver
- [ ] Collision detection and resolution
- [ ] First-person character controller
- [ ] Playable test environment
- [ ] Rigid-body dynamics
- [ ] Terrain generation

### Rendering

- [x] Forward rendering
- [ ] Physically based rendering
- [ ] Multi-light support
- [ ] Shadow mapping
- [ ] Particle system
- [ ] Rain and snow effects
- [ ] GPU-accelerated particle simulation
- [ ] Image-based lighting
- [ ] HDR rendering and post-processing
- [ ] Frustum culling
- [ ] Deferred rendering
- [ ] GPU-driven rendering
- [ ] Global illumination

## Turbulent

Turbulent is a long-term personal game project inspired by survival and extraction shooters.

For now, development is focused on building the underlying engine and establishing the foundations for gameplay.

## Project Structure

```text
src/
|-- Turbulent/      Game-specific systems
|-- assetManager/   Asset and resource management
|-- camera/         Camera systems
|-- engine/         Engine lifecycle
|-- input/          Input handling
|-- logging/        Logging utilities
|-- physics/        Physics simulation
|-- renderer/       Rendering pipeline
|-- scene/          Scene management and editor
|-- shader/         Shader management
|-- types/          Shared engine data types
|-- util/           Utility functions
`-- window/         Window management
```

## Building

TEngine is currently a solo development project, primarily developed and tested on Windows using Visual Studio and CMake.

Improved build documentation, support for external developers, and Linux compatibility are planned for the future.

## Resources

Some of the resources that have influenced my learning and development of TEngine.

### Books

- *Real-Time Rendering*, 4th Edition
- [Physically Based Rendering: From Theory to Implementation](https://pbr-book.org/)

### Online Resources

- [LearnOpenGL](https://learnopengl.com/)

### Research Papers

*To be expanded as new rendering and simulation techniques are implemented.*

## Built With

- C++
- OpenGL
- GLFW
- GLAD
- GLM
- Dear ImGui
- stb_image
- CMake

## License

Engine source code is released under the [MIT License](LICENSE). Third-party libraries and assets retain their respective licenses.

## Find Me

- [Portfolio](https://dylankauffman.com)
- [GitHub](https://github.com/Ljuvay)
- [YouTube — Dev Logs & Demos](https://www.youtube.com/@Luvayy)
