#pragma once
#include "figure.hpp"
#include <string>

void saveLinePoints(const std::string& filename, const Point* points, int count, double width, double height, double deviation, const Line& target);
void saveNoisePoints(const std::string& filename, const Point* points, int count);
void saveResultLine(const std::string& filename, const Line& foundLine, int inliers);

Point* mergeRANSAC(const Point* line, int linesize, const Point* noise, int noisesize, int& totalsize);
Line RANSAC(const Point* points, int totalPoints, int iterations, double threshold, int& bestInliers);