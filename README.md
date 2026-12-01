# OpenGL 3D engine

The engine uses Qt 6 for its window, OpenGL context and input. It requires the
Qt 6 Gui and OpenGL development packages, an X11 display (or XWayland), GLEW,
GLM, stb, tinyobjloader, nlohmann-json and OpenGL development libraries.
On Debian, the Qt packages are `qt6-base-dev` and `libqt6opengl6-dev`.

Build and run from the project directory:

```sh
make
./opengl_lighting
```

The default model is `assets/models/radio/radio.obj`. Use
`--data assets/models/dino` to select the dino model. Model texture PNGs are
ignored by Git and must be provided separately.

Use the mouse to look around, W/A/S/D to move, arrow keys to turn or move
vertically, and Escape to quit. `--fullscreen`, `--debug` and `--screenshot`
are also available. Screenshots are saved in `png/` after camera movement.
Mouse capture currently requires Qt's XCB backend, including on Wayland
desktops; native Wayland mouse capture is not supported.

Run the input tests with `make test`.
