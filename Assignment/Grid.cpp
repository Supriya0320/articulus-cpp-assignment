#include "Grid.h"
#include <algorithm>

Grid::Grid(int size) : _size(size), _spacing(1.0), _selected(size * size, false) {}

bool Grid::contains(int col, int row) const
{
    return col >= 0 && col < _size && row >= 0 && row < _size;
}

bool Grid::isSelected(int col, int row) const { return _selected[row * _size + col]; }

void Grid::setSelected(int col, int row, bool selected)
{
    if (contains(col, row)) _selected[row * _size + col] = selected;
}

void Grid::toggle(int col, int row)
{
    if (contains(col, row)) setSelected(col, row, !isSelected(col, row));
}

void Grid::clear() { std::fill(_selected.begin(), _selected.end(), false); }

std::vector<Point> Grid::selectedPoints() const
{
    std::vector<Point> points;
    for (int row = 0; row < _size; ++row)
        for (int col = 0; col < _size; ++col)
            if (isSelected(col, row)) points.push_back(Point(col, row));
    return points;
}

void Grid::layout(int width, int height)
{
    // size - 1 gaps between points, plus one gap of margin on each side.
    const int side = std::min(width, height);
    _spacing = std::max(side, 1) / static_cast<double>(_size + 1);
    const double extent = _spacing * (_size - 1);
    _origin = Point((width - extent) / 2.0, (height - extent) / 2.0);
}

Point Grid::toGrid(int px, int py) const
{
    return Point((px - _origin.x) / _spacing, (py - _origin.y) / _spacing);
}

Point Grid::toCanvas(const Point& p) const
{
    return Point(_origin.x + p.x * _spacing, _origin.y + p.y * _spacing);
}
