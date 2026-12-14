#include "CircleAlgorithms.h"
#include <algorithm>
#include <cmath>

namespace
{
    int nearestIndex(double v) { return static_cast<int>(std::floor(v + 0.5)); }

    bool adjacent(const Point& a, const Point& b)
    {
        return std::fabs(a.x - b.x) <= 1.0 && std::fabs(a.y - b.y) <= 1.0;
    }

    // The two passes can leave an extra corner point where they meet. Remove any point
    // whose neighbours on the ring already touch, worst fitting first.
    void thin(const Circle& circle, Grid& grid)
    {
        const Point c = circle.center;
        std::vector<Point> ring = grid.selectedPoints();
        std::sort(ring.begin(), ring.end(), [c](const Point& a, const Point& b) {
            return std::atan2(a.y - c.y, a.x - c.x) < std::atan2(b.y - c.y, b.x - c.x);
        });
        while (ring.size() > 4) {
            std::size_t worst = ring.size();
            double worstError = -1.0;
            for (std::size_t i = 0; i < ring.size(); ++i) {
                const Point& before = ring[(i + ring.size() - 1) % ring.size()];
                const Point& after = ring[(i + 1) % ring.size()];
                const double error = std::fabs(distance(ring[i], c) - circle.radius);
                if (error > worstError && adjacent(before, after)) { worst = i; worstError = error; }
            }
            if (worst == ring.size()) return;
            grid.setSelected(static_cast<int>(ring[worst].x), static_cast<int>(ring[worst].y), false);
            ring.erase(ring.begin() + worst);
        }
    }
}

double distance(const Point& a, const Point& b)
{
    const double dx = a.x - b.x, dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

// Where the circle is flatter than 45 degrees it crosses each column once per side,
// so take the nearest row in every such column. Where it is steeper, do the same
// with rows and columns swapped. This leaves no gaps and no doubled thickness, and
// visits O(n) grid lines instead of testing all n*n points against a tolerance.
void rasterizeCircle(const Circle& circle, Grid& grid)
{
    grid.clear();
    const double r = circle.radius;
    if (r <= 0.0) return;

    const Point c = circle.center;
    // Half a cell of overlap keeps the two passes joined at the 45-degree seams.
    const double limit = r / std::sqrt(2.0) + 0.5;
    for (int i = 0; i < grid.size(); ++i) {
        const double dx = i - c.x;
        if (std::fabs(dx) <= limit && std::fabs(dx) <= r) {
            const double dy = std::sqrt(r * r - dx * dx);
            grid.setSelected(i, nearestIndex(c.y - dy), true);
            grid.setSelected(i, nearestIndex(c.y + dy), true);
        }
        const double dy = i - c.y;
        if (std::fabs(dy) <= limit && std::fabs(dy) <= r) {
            const double across = std::sqrt(r * r - dy * dy);
            grid.setSelected(nearestIndex(c.x - across), i, true);
            grid.setSelected(nearestIndex(c.x + across), i, true);
        }
    }
    thin(circle, grid);
    // A circle smaller than one cell may cross no grid line near its extremes.
    if (r < 1.0 && grid.selectedPoints().empty())
        grid.setSelected(nearestIndex(c.x), nearestIndex(c.y), true);
}