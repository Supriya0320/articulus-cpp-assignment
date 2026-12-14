// Problem 1: click and drag to draw a circle, release to rasterize it.
#include "GridCanvas.h"
#include <algorithm>

namespace
{
    class RasterCanvas : public GridCanvas
    {
    public:
        RasterCanvas() : _dragging(false) {}

        void onMouseButton(int button, int state, int x, int y) override
        {
            if (button != GLUT_LEFT_BUTTON) return;
            if (state == GLUT_DOWN) {
                _grid.clear();
                _circle.center = laidOutGrid().toGrid(x, y); // exact position, no snapping
                _circle.radius = 0.0;
                _dragging = true;
            } else if (_dragging) {
                onMouseMotion(x, y);
                _dragging = false;
                rasterizeCircle(_circle, _grid);
            }
            refresh();
        }

        void onMouseMotion(int x, int y) override
        {
            if (!_dragging) return;
            _circle.radius = distance(_circle.center, laidOutGrid().toGrid(x, y));
            refresh();
        }

    protected:
        void drawOverlay() override
        {
            if (_circle.radius <= 0.0) return;
            drawGridCircle(_circle, Colors::Blue, ThickLine);
            if (!_dragging) drawBounds();
        }

    private:
        // Inner and outer circles: nearest and farthest highlighted point from the centre.
        void drawBounds()
        {
            const std::vector<Point> points = _grid.selectedPoints();
            if (points.empty()) return;
            Circle inner = _circle, outer = _circle;
            inner.radius = outer.radius = distance(_circle.center, points.front());
            for (const Point& p : points) {
                const double d = distance(_circle.center, p);
                inner.radius = std::min(inner.radius, d);
                outer.radius = std::max(outer.radius, d);
            }
            drawGridCircle(inner, Colors::Red, ThinLine);
            drawGridCircle(outer, Colors::Red, ThinLine);
        }

        Circle _circle;
        bool _dragging;
    };

    GridCanvas* makeCanvas() { return new RasterCanvas(); }
}

int main(int argc, char** argv)
{
    runCanvas(argc, argv, makeCanvas, "Problem 1: Circle Rasterization");
    return 0;
}
