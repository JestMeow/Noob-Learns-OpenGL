# What is this?
This repository contains code I've written to play around with OpenGL. Not really meant for the public to see, but whatever...

## Noob Learns OpenGL
Since I am still quite new to this, this may contain some code which may be considered as bad practice. So you are free to laugh at it all you want. Maybe you can give me some tips by emailing me...

Some "apps" I've written here purposely lack abstraction. This is for the ease of understanding for my future self, and potentially other folks who stumbled apon this repository.

I will continue to update this repository, adding more "apps" as I experiment more with the graphics API until I get good at it.

### Lists of Apps so far
- triangle
- wireframe_cube
- normal_cube

- cube_stuff

## Building
This project(s) currently only uses the libraries GLFW, and GLM.

Even though GLM is a header library, I've linked it from an external file path rather than copy and pasting the headers in the project(s).

On the other hand, I've built GLFW from its source code, which means the ```CMakeLists.txt``` refers to their root path. This is the same for GLM.

The mininum CMake version should be 3.3.

### Bash Scripts
I've whipped up two bash scripts to automate some tasks.

- ```cmake_set.sh``` accepts one or two arguments. First one being the app selected, and second is ```r``` which runs the ```run.sh``` script at the end of setting up the CMake stuff.

- ```run.sh``` builds the program and runs the executable afterwards.


