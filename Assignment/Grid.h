#ifndef Grid_h
#define Grid_h
#include <vector>

//! A position in grid space: one unit is the spacing between neighbouring grid points.
struct Point { double x; double y; Point(double px = 0.0, double py = 0.0) : x(px), y(py) {} };

//! Selection state of a square grid, plus the mapping between grid space and canvas pixels.
class Grid
{
public:
    explicit Grid(int size);
    int size() const { return _size; }
    bool contains(int col, int row) const;
    bool isSelected(int col, int row) const;
    void setSelected(int col, int row, bool selected);
    void toggle(int col, int row);
    void clear();
    std::vector<Point> selectedPoints() const;

    //! Centre the grid in a canvas of the given pixel size, preserving its aspect ratio.
    void layout(int width, int height);
    Point toGrid(int px, int py) const;
    Point toCanvas(const Point& p) const;
    double toCanvasLength(double length) const { return length * _spacing; }

private:
    int _size;
    double _spacing;
    Point _origin;
    std::vector<bool> _selected;
};
#endif
