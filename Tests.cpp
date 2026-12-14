// Console tests for the geometry code (no OpenGL needed).
#include "CircleAlgorithms.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

static int failures = 0;
static void check(bool ok, const char* name)
{
    std::cout << (ok ? "PASS " : "FAIL ") << name << std::endl;
    if (!ok) ++failures;
}

static std::vector<Point> three(Point a, Point b, Point c)
{
    std::vector<Point> v; v.push_back(a); v.push_back(b); v.push_back(c); return v;
}

int main()
{
    Grid grid(20);
    Circle c, out;
    double worst = 0.0;
    bool connected = true;
    std::srand(1);
    for (int t = 0; t < 20000; ++t) {
        c.radius = 1.0 + (std::rand() % 700) / 100.0;
        c.center = Point(8.0 + (std::rand() % 300) / 100.0, 8.0 + (std::rand() % 300) / 100.0);
        rasterizeCircle(c, grid);
        const std::vector<Point> pts = grid.selectedPoints();
        for (const Point& p : pts) {
            worst = std::max(worst, std::fabs(distance(p, c.center) - c.radius));
            int neighbours = 0;
            for (const Point& q : pts)
                if (std::fabs(p.x - q.x) <= 1 && std::fabs(p.y - q.y) <= 1) ++neighbours;
            if (c.radius > 2.0 && neighbours < 3) connected = false; // itself + 2
        }
    }
    check(worst <= 0.71, "rasterized points stay within 0.71 units of the circle");
    check(connected, "rasterized ring has no gaps");
    check(fitCircle(three(Point(5, 0), Point(10, 5), Point(5, 10)), out)
          && distance(out.center, Point(5, 5)) < 1e-6 && std::fabs(out.radius - 5) < 1e-6, "exact fit");
    check(!fitCircle(three(Point(1, 1), Point(2, 2), Point(3, 3)), out), "collinear rejected");
    check(!fitCircle(std::vector<Point>(2), out), "two points rejected");
    return failures;
}
