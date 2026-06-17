# FdF – 42 Project

##  About the Project
**FdF** (*Fil de Fer*, meaning “wireframe” in French) is one of the most iconic graphical projects of the *42 Common Core*. 
The goal is to create a **3D wireframe representation** of a landscape from a map file, where each number represents an altitude (z-axis).

Using the **MiniLibX** graphical library, the project focuses on:
- Drawing pixels on a window
- Applying **3D projection** and **2D transformations**
- Managing **keyboard and event inputs**
- Creating a fully interactive **wireframe visualizer**

---

##  Core Concept
FdF takes a text file as input, where each number corresponds to a height (z value). 
Example of a map file:

```

0 0 0 0
0 1 1 0
0 1 2 1
0 0 0 0

```

Each number is a point in 3D space `(x, y, z)` that is projected onto a 2D screen. 
You must connect adjacent points with lines to form a **wireframe grid** representing a 3D landscape.

---

##  Features

 **3D to 2D Projection**
- Isometric projection (default)
- Optionally parallel/orthographic projection

 **User Interaction**
- Move the map (arrow keys)
- Zoom in/out
- Rotate on X, Y, and Z axes
- Change elevation scale (Z factor)
- Change colors dynamically

 **File Parsing**
- Read `.fdf` files line by line 
- Store coordinates and color values (if present in hexadecimal) 
- Handle memory allocation safely

**Graphics Rendering**
- Draw pixels, lines, and grids using **Bresenham’s algorithm**
- Real-time refresh and redraw 
- Anti-flickering rendering logic

##  Compilation

### Build the project
```bash
make
````

This will compile your FdF project into the executable:

```
fdf
```

To clean:

```bash
make clean   # Remove object files
make fclean  # Remove binaries
make re      # Recompile everything
```

---

##  Usage

### Run the program

```bash
./fdf maps/42.fdf
```

### Example Map Preview

```
     /\      
    /  \     
   /____\    
```

The program opens a window and renders a **3D wireframe** of the provided map.

---

## 🎮 Controls

| Key         | Action                           |
| ----------- | -------------------------------- |
| ⬅️ ➡️ ⬆️ ⬇️ | Move the map                     |
| `+` / `-`   | Zoom in/out                      |
| `W` / `S`   | Rotate around X axis             |
| `A` / `D`   | Rotate around Y axis             |
| `Q` / `E`   | Rotate around Z axis             |
| `Z` / `X`   | Increase/decrease altitude scale |
| `C`         | Change color scheme              |
| `ESC`       | Exit the program                 |

---

##  Technical Concepts

###  Isometric Projection

Used to convert 3D points `(x, y, z)` into 2D coordinates `(x’, y’)`.

Formula:

```c
x’ = (x - y) * cos(0.523599);
y’ = (x + y) * sin(0.523599) - z;
```

> 0.523599 radians = 30° (the standard isometric angle)

---

###  Line Drawing (Bresenham’s Algorithm)

The algorithm calculates all the pixels that form a straight line between two points using only **integer operations**, ensuring perfect pixel alignment.

---

###  Event Handling (MiniLibX)

The **MiniLibX** handles user input and window rendering:

* `mlx_init()` – initialize the library
* `mlx_new_window()` – create a display window
* `mlx_put_pixel()` / `mlx_pixel_put()` – draw pixels
* `mlx_hook()` – handle keyboard and window events
* `mlx_loop()` – manage the render loop

---

##  Learning Objectives

Through **FdF**, you’ll gain deep understanding of:

*  **3D projection mathematics**
*  **Graphics rendering pipeline**
*  **Color management (RGB & hexadecimal)**
*  **Event-driven programming**
* **Geometry and matrix transformations**

---

##  Dependencies

### MiniLibX

Make sure you have the MiniLibX library installed.
On macOS:

```bash
brew install mlx
```

On Linux (Ubuntu/Debian):

```bash
sudo apt-get install libmlx-dev libxext-dev libx11-dev
```

---

##  Example Usage

### Run a test map

```bash
./fdf maps/africa.fdf
```

### Output

The program opens a window showing the **3D wireframe representation** of the terrain described by the map file.

You can zoom, rotate, and move the model interactively.

---

##  Why It Matters

**FdF** is your first step into **computer graphics and visualization**.
It bridges the gap between **mathematics, geometry, and programming**, showing how formulas can generate visual beauty.

It’s the perfect introduction to:

* 3D engines
* Rendering pipelines
* Game development
* Computer-aided design (CAD)

After mastering FdF, you’ll be better prepared for advanced graphical projects such as:

*  **cub3d**
*  **fract-ol**
*  **miniRT**

---

##  Makefile Commands

| Command       | Description         |
| ------------- | ------------------- |
| `make`        | Compile the program |
| `make clean`  | Remove object files |
| `make fclean` | Remove binaries     |
| `make re`     | Rebuild everything  |

---

##  Conclusion

The **FdF** project is a beautiful mix of **logic, math, and art**.
It challenges you to transform raw numerical data into an elegant and interactive 3D visualization.
By completing this project, you’ll learn how to **think in 3D**, **code efficiently**, and **control graphical rendering at the pixel level**.

---

> *“FdF teaches that even numbers can create mountains"
