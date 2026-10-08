# Catan

## What you need
- [CMake](https://cmake.org/download)
- [Ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages)
- [vcpkg](https://learn.microsoft.com/en-us/vcpkg/get_started/get-started)
- Most IDEs also come with these preinstalled

## vcpkg
This is a package manager that makes adding libraries/dependencies very easy, and also compile much quicker.
Just follow the first two steps in the getting started link according to what terminal you are using.
I've configured the CMake project to work out of the box already.

If you want to add a dependency you can look up the name of the port add it manually to the `vcpkg.json` file,
or in the terminal type `vcpkg add port "dependency-name"`.

The libraries I've added are:
- SDL3: windowing/input/audio
- GLM: 2D/3D math
- GLAD: graphics/OpenGL

## Other Stuff

I found some guides on implementing hex grids in games. The cube coordinate system seems
like the best option.

- https://www.redblobgames.com/grids/hexagons/
- https://www.redblobgames.com/grids/hexagons/implementation.html
