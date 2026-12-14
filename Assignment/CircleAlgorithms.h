#ifndef CircleAlgorithms_h
#define CircleAlgorithms_h
#include "Grid.h"

struct Circle { Point center; double radius; Circle() : radius(0.0) {} };

double distance(const Point& a, const Point& b);

//! Select the grid points that best represent the circle's circumference.
void rasterizeCircle(const Circle& circle, Grid& grid);

//! Least-squares circle through the points (minimises squared radial distance).
//! Returns false for fewer than three points or (nearly) collinear points.
bool fitCircle(const std::vector<Point>& points, Circle& result);
#endif
