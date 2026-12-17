#include "Geometry.h"

double rectangle_area(double width, double height)
{
    return width * height;
}

double circle_area(double radius)
{
    constexpr double PI = 3.141592653589793;

    return PI * radius * radius;
}