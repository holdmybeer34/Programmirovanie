#include <iostream>
#include "mathematics.hpp"
#include "figure.hpp"
#include <fstream>

void saveLinePoints(const std::string& filename, const Point* points, int count, double width, double height, double deviation, const Line& target){
    std::ofstream out(filename);

    out << "# " << width << " " << height << " " << deviation << " "
        << target.a << " " << target.b << " " << target.c << "\n";

    for (int i = 0; i < count; ++i) {
        out << points[i].x << " " << points[i].y << "\n";
    }
}
void saveNoisePoints(const std::string& filename, const Point* points, int count){
    std::ofstream out(filename);

    for (int i = 0; i < count; ++i) {
        out << points[i].x << " " << points[i].y << "\n";
    }
}
void saveResultLine(const std::string& filename, const Line& foundLine, int inliers){
    std::ofstream out(filename);

    out << "# " << inliers << "\n";
    out << foundLine.a << " " << foundLine.b << " " << foundLine.c << "\n";
}

Point* mergeRANSAC(const Point* line, int linesize, const Point* noise, int noisesize, int& totalsize){
    int totalpoints = linesize + noisesize;
    Point* merged = new Point[totalpoints];

    for (int i = 0; i < linesize; i++){
        merged[i] = line[i];
    }
    for (int i = 0; i < noisesize; i++){
        merged[linesize + i] = noise[i];
    }

    return merged;
}

Line RANSAC(const Point* points, int totalPoints, int iterations, double threshold, int& bestInliers){
    Line bestLine(Point{0.0, 0.0}, Point{1.0, 0.0});
    bestInliers = -1;

    for (int i = 0; i < iterations; ++i) {
        int x1 = std::rand() % totalPoints;
        int x2 = std::rand() % totalPoints;

        if (x1 == x2) continue;

        const Point& p1 = points[x1];
        const Point& p2 = points[x2];

        if (std::abs(p1.x - p2.x) < 0 && std::abs(p1.y - p2.y) < 0){
            continue;
        }

        Line candidate(p1, p2);
        int inliers = 0;

        for (int i = 0; i < totalPoints; ++i){
            if (candidate.distToLine(points[i]) <= threshold) {
                ++inliers;
            }
        }

        if (inliers > bestInliers){
            bestInliers = inliers;
            bestLine = candidate;
        }
    }
    return bestLine;
}