#include "figure.hpp"
#include "generator.hpp"
#include <cmath>
#include <cstdlib>


Line::Line(const Point& first, const Point& second){
    p1 = first;
    p2 = second;

    double dx = second.x - first.x;
    double dy = second.y - first.y;
    double len = std::sqrt(dx * dx + dy * dy);

    a = -dy / len;
    b = dx / len;
    c = -(a * first.x + b * first.y);
}

double Line::distToLine(const Point& p) const{
    return std::abs(a * p.x + b * p.y + c);
}

double Line::getY(double x) const{
    return -(a * x + c) / b;
}

Generator::Generator(double width, double height, unsigned int seed){
    width_ = width;
    height_ = height;
    seed_ = seed;
    srand(seed_);
}

double Generator::randomInterval(double min, double max) const{
    double normalize = static_cast<double>(rand()) / RAND_MAX;
    return min + normalize * (max - min);
}

Point* Generator::generateLine(int count, Line& line, double deviation, int& onscreen){
    Point* linepoints = new Point[count];
    onscreen = 0;

    for (int i = 0; i < count; i++){
        double temp = randomInterval(0.0, 1.0);

        double x1 = line.p1.x + temp * (line.p2.x - line.p1.x);
        double y1 = line.p1.y + temp * (line.p2.y - line.p1.y);

        double offset = randomInterval(-deviation, deviation);
        double px = x1 + line.a * offset;
        double py = y1 + line.b * offset;

        if (px >= 0.0 && px <= width_ && py >= 0.0 && py <= height_){
            linepoints[onscreen] = {px, py};
            onscreen++;
        } 
    }

    return linepoints;
}

Point* Generator::generateNoise(int count){
    Point* noisepoints = new Point[count];

    for (int i = 0; i < count; i++){
        double px = randomInterval(0.0, width_);
        double py = randomInterval(0.0, height_);

        if (px >= 0.0 && px <= width_ && py >= 0.0 && py <= height_) noisepoints[i] = {px, py};
    }

    return noisepoints;
}