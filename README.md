# Circle Rasterization and Best-Fit Circle

**Author:** Supriya Nimmarajula

## Build and run (Windows)

### VS Code
1. Install Visual Studio Build Tools with "Desktop development with C++".
2. Open this folder in VS Code and run `.\build.bat` in the terminal.
3. Run `.\build\Problem1.exe` or `.\build\Problem2.exe`.

### Visual Studio
1. Open `Assignment.sln` (Visual Studio 2013 format). On newer versions, accept "Retarget solution".
2. Choose Win32 and build the solution.
3. Set `Problem1` or `Problem2` as the startup project and press F5.

The supplied GLUT library is 32-bit, so build for Win32 only. No other third-party libraries are used.

## Controls
| Program | Controls |
| --- | --- |
| Problem1 | Left-drag from centre to boundary, release to rasterize. Esc quits |
| Problem2 | Left-click toggles a point. G fits, C clears. Esc quits |

## Design
| File | Responsibility |
| --- | --- |
| Grid | Point selection and grid/canvas coordinate mapping |
| CircleRasterizer, CircleFitter | Geometry only, no OpenGL |
| GridCanvas | Shared drawing and keyboard handling |
| Problem1, Problem2 | Input behaviour of each program |
| Canvas | Supplied framework, plus a mouse-motion callback |

All geometry is in grid units (1 = point spacing), so circle centres are never snapped and shapes stay correct when the window is resized.

## Algorithms

### Rasterization
A point represents the circle if it is nearest to a place where the circle crosses a grid line. Columns are used where the curve is flatter than 45 degrees and rows where it is steeper, with half a cell of overlap at the joins. Redundant corner points are then removed, worst fitting first.

Only one pass along the n grid columns and rows is needed to find candidates. Collecting them scans the n x n grid, and removing redundant points is quadratic in the number of highlighted points, which is small here.

The red circles use the smallest and largest distance from the centre to any highlighted point.

### Best fit
The goal is to minimise the sum of (distance to centre - r)^2.

1. **Estimate:** solve u^2 + v^2 = Au + Bv + C by linear least squares about the centroid (3x3 system, Gaussian elimination with partial pivoting). The centre offset is (A/2, B/2) and r^2 = C + (A^2 + B^2)/4.
2. **Refine:** damped Gauss-Newton on the true distances, because the estimate can be biased on short arcs.

Fewer than 3 points, collinear points and radii above 100 grid units are rejected with a console message.

## Tests
`Tests.cpp` checks rasterization accuracy and gaps on 20,000 random circles, an exact fit and invalid inputs. In an x86 Developer Command Prompt:

    cl /EHsc /IAssignment Tests.cpp Assignment\Grid.cpp Assignment\CircleRasterizer.cpp Assignment\CircleFitter.cpp
    Tests.exe

## Limitations
- The supplied `drawCircle` uses whole pixels and 72 segments, so very large circles look slightly faceted.
- Parts of a circle outside the grid highlight nothing.
- The ellipse extra credit is not implemented.