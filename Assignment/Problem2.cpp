// Problem 2: click to toggle points, G fits a circle, C clears.
#include "GridCanvas.h"
#include <cmath>
#include <iostream>

namespace
{
    const double kClickRadius = 0.45; // grid units around a point that count as a hit

    class FitCanvas : public GridCanvas
    {
    public:
        FitCanvas() : _hasFit(false) {}

        void onMouseButton(int button, int state, int x, int y) override
        {
            if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;
            const Point p = laidOutGrid().toGrid(x, y);
            const int col = static_cast<int>(std::floor(p.x + 0.5));
            const int row = static_cast<int>(std::floor(p.y + 0.5));
            if (!_grid.contains(col, row) || distance(p, Point(col, row)) > kClickRadius) return;
            _grid.toggle(col, row);
            _hasFit = false; // the old circle no longer matches the selection
            refresh();
        }

    protected:
        void onKey(unsigned char key) override
        {
            if (key == 'g' || key == 'G') {
                _hasFit = fitCircle(_grid.selectedPoints(), _circle);
                if (!_hasFit)
                    std::cout << "Select at least 3 points that are not on (or near) a line." << std::endl;
            } else if (key == 'c' || key == 'C') {
                _grid.clear();
                _hasFit = false;
            }
        }

        void drawOverlay() override
        {
            if (_hasFit) drawGridCircle(_circle, Colors::Blue, ThickLine);
        }

    private:
        Circle _circle;
        bool _hasFit;
    };

    GridCanvas* makeCanvas() { return new FitCanvas(); }
}

int main(int argc, char** argv)
{
    runCanvas(argc, argv, makeCanvas, "Problem 2: Best-Fit Circle");
    return 0;
}
