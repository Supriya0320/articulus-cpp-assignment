#include "GridCanvas.h"
#include <cmath>
#include <cstdlib>

namespace
{
    const int kGridSize = 20;
    const int kWindowSize = 600;
    const unsigned char kEscape = 27;
    int toPixel(double v) { return static_cast<int>(std::floor(v + 0.5)); }
}

GridCanvas::GridCanvas() : _grid(kGridSize) {}

const Grid& GridCanvas::laidOutGrid()
{
    _grid.layout(_width, _height);
    return _grid;
}

void GridCanvas::display()
{
    clear();
    laidOutGrid();
    for (int row = 0; row < _grid.size(); ++row) {
        for (int col = 0; col < _grid.size(); ++col) {
            const Color& color = _grid.isSelected(col, row) ? Colors::Blue : Colors::Gray;
            const Point p = _grid.toCanvas(Point(col, row));
            drawPoint(toPixel(p.x), toPixel(p.y), color.red, color.green, color.blue);
        }
    }
    drawOverlay();
    swapBuffers();
}

void GridCanvas::drawGridCircle(const Circle& circle, const Color& color, GLfloat lineWidth)
{
    const Point center = _grid.toCanvas(circle.center);
    glLineWidth(lineWidth);
    drawCircle(toPixel(center.x), toPixel(center.y), toPixel(_grid.toCanvasLength(circle.radius)),
               color.red, color.green, color.blue);
    glLineWidth(ThinLine);
}

void GridCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == kEscape) std::exit(0);
    onKey(key);
    refresh();
}

void runCanvas(int argc, char** argv, GridCanvas* (*makeCanvas)(), const char* title)
{
    glutInit(&argc, argv);
    makeCanvas()->create(kWindowSize, kWindowSize, title); // Canvas takes ownership
    glutMainLoop();
}
