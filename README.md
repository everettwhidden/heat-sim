# Heat Sim

![heat spreading across a plate](docs/heat.gif)

## Build (Mac)

```bash
brew install glfw
clang++ -std=c++17 -O3 src/window.cpp -o window -I/opt/homebrew/include -L/opt/homebrew/lib -lglfw -framework OpenGL
./window
```

Left click heats, right click cools.