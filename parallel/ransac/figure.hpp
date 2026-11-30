#pragma once

struct Point{
    double x = 0.0;
    double y = 0.0;
};

struct Line{
    double a = 0.0;
    double b = 0.0;
    double c = 0.0;
    Point p1;
    Point p2;

    Line(const Point& first, const Point& second);

    double distToLine(const Point& p) const;
    double getY(double x) const;
};