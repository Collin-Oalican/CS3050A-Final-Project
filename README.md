# Catan

## What you need
- [CMake](https://cmake.org/download)
- [Ninja](https://github.com/ninja-build/ninja/wiki/Pre-built-Ninja-packages)
- [vcpkg](https://learn.microsoft.com/en-us/vcpkg/get_started/get-started)
- Most IDEs also come with these preinstalled

## Compatibility
- Windows: yes
- Linux: yes
- Mac: no

## How to build

1) Install the tools listed above, and set the environment variable $VCPKG_ROOT as described [here](https://learn.microsoft.com/en-us/vcpkg/get_started/get-started)

2) Clone the repository
```
$ git clone --recurse-submodules
```
If you already have the repo and the submodules aren't working (might appear as "no CMakeLists found in this directory etc."), run:
```
$ git submodule update --init --recursive    
```

3) Build

CLI: (on windows this MUST be through the "x64 native tools powershell/cmd prompt (just search for this if you have MSVC installed)")
```
$ cmake --preset x64-release
$ cmake --build --preset x64-release
```
CLion: (on windows should be set to use MSVC build tools for best results)
1) Enable the cmake presets
2) Be sure to select one of the presets listed in this project before compiling

Visual Studio: (remember you need to run `vcpkg integrate install` first for VS to use it properly)
1) Open project folder
2) Select preset and target on the top bar (which executable etc, it may not be on the client/server by default)
3) Build project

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


