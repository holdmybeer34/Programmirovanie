#pragma once
#include "figure.hpp"

class Generator{
    public:
        Generator(double width, double height, unsigned int seed);
        ~Generator(){};

        Point* generateLine(int pointcount, Line& line, double deviation, int& onscreen);
        Point* generateNoise(int count);
    
    private:
        double width_;
        double height_;
        unsigned int seed_;

        double randomInterval(double min, double max) const;
};