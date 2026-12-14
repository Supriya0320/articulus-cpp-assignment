#include "CircleAlgorithms.h"
#include <algorithm>
#include <array>
#include <cmath>

namespace
{
    typedef std::array<std::array<double, 4>, 3> System; // 3x3 matrix | right-hand side
    const double kSingular = 1e-9;
    const double kMaxRadius = 100.0; // grid units; anything larger looks like a line
    const int kMaxIterations = 50;

    bool solve(System m, std::array<double, 3>& x)
    {
        for (int k = 0; k < 3; ++k) {
            int pivot = k;
            for (int i = k + 1; i < 3; ++i)
                if (std::fabs(m[i][k]) > std::fabs(m[pivot][k])) pivot = i;
            if (std::fabs(m[pivot][k]) < kSingular) return false;
            std::swap(m[k], m[pivot]);
            for (int i = k + 1; i < 3; ++i) {
                const double f = m[i][k] / m[k][k];
                for (int j = k; j < 4; ++j) m[i][j] -= f * m[k][j];
            }
        }
        for (int i = 2; i >= 0; --i) {
            double sum = m[i][3];
            for (int j = i + 1; j < 3; ++j) sum -= m[i][j] * x[j];
            x[i] = sum / m[i][i];
        }
        return true;
    }

    void accumulate(System& m, const std::array<double, 3>& row, double rhs)
    {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) m[i][j] += row[i] * row[j];
            m[i][3] += row[i] * rhs;
        }
    }

    double squaredError(const std::vector<Point>& points, const Circle& c)
    {
        double sum = 0.0;
        for (const Point& p : points) {
            const double e = distance(p, c.center) - c.radius;
            sum += e * e;
        }
        return sum;
    }

    // Stage 1: linear estimate from u*u + v*v = A*u + B*v + C, centred on the centroid.
    bool algebraicFit(const std::vector<Point>& points, Circle& result)
    {
        Point mean;
        for (const Point& p : points) { mean.x += p.x; mean.y += p.y; }
        mean.x /= points.size();
        mean.y /= points.size();

        System m = System();
        double suu = 0.0, svv = 0.0, suv = 0.0;
        for (const Point& p : points) {
            const double u = p.x - mean.x, v = p.y - mean.y;
            suu += u * u; svv += v * v; suv += u * v;
            const std::array<double, 3> row = { { u, v, 1.0 } };
            accumulate(m, row, u * u + v * v);
        }
        // The scatter matrix is singular exactly when all points lie on one line.
        const double trace = suu + svv;
        std::array<double, 3> s;
        if (suu * svv - suv * suv <= kSingular * trace * trace || !solve(m, s)) return false;

        result.center = Point(mean.x + s[0] / 2.0, mean.y + s[1] / 2.0);
        result.radius = std::sqrt(s[2] + (s[0] * s[0] + s[1] * s[1]) / 4.0);
        return true;
    }

    // Stage 2: Gauss-Newton on the true radial distances, halving any step that
    // would increase the error. This corrects the algebraic bias on short arcs.
    void refine(const std::vector<Point>& points, Circle& circle)
    {
        for (int iteration = 0; iteration < kMaxIterations; ++iteration) {
            System m = System();
            for (const Point& p : points) {
                const double d = distance(p, circle.center);
                if (d < kSingular) continue;
                const std::array<double, 3> jacobian = { {
                    (circle.center.x - p.x) / d, (circle.center.y - p.y) / d, -1.0 } };
                accumulate(m, jacobian, circle.radius - d);
            }
            std::array<double, 3> step;
            if (!solve(m, step)) return;

            const double error = squaredError(points, circle);
            bool improved = false;
            for (double scale = 1.0; scale > 1e-4 && !improved; scale /= 2.0) {
                Circle next = circle;
                next.center.x += scale * step[0];
                next.center.y += scale * step[1];
                next.radius += scale * step[2];
                if (squaredError(points, next) < error) { circle = next; improved = true; }
            }
            if (!improved) return;
        }
    }
}

bool fitCircle(const std::vector<Point>& points, Circle& result)
{
    Circle circle;
    if (points.size() < 3 || !algebraicFit(points, circle)) return false;
    refine(points, circle);
    if (!(circle.radius > 0.0 && circle.radius <= kMaxRadius)) return false;
    result = circle;
    return true;
}
