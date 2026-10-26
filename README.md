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

## Running
In order to run the client run the catan-client executable
if you want a local server add the 'server' argument
terminal debug commands that are programmed are:
    'q' quits (quiting through the gui is not currently supported)
    'i' sends "test message" to the local server
    'connect <ip> <port>' connects to a server instance at the specified ip and port
    'msg <message>' when connected to a server sends <message> which will be written to the server.log file while specifying which number connection sent the message.

## Other Stuff

I found some guides on implementing hex grids in games. The cube coordinate system seems
like the best option.

- https://www.redblobgames.com/grids/hexagons/
- https://www.redblobgames.com/grids/hexagons/implementation.html


