#include <mpi.h>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include "figure.hpp"
#include "generator.hpp"
#include "mathematics.hpp"
#include "mpi_proto.h"

int main(int argc, char** argv){
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Status stat;

    double start, finish;

    const double width = 1920.0;
    const double height = 1080.0;
    unsigned int seed = static_cast<unsigned int>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count()
    );
    srand(seed);

    const int linePointCount = 100;
    const int noisePointCount = 2500;
    int totalPoints = linePointCount + noisePointCount;
    const double deviation = 20.0;
    const int iterations = 1660;

    Point p1;
    Point p2;
    int inlayers = 0;

    Point* ransac = new Point[totalPoints];
    Line bestLine({0,0},{0,0});
    int onscreenCount = 0;

    if (rank == 0){
        Point* linePoints = nullptr;
        Point* noisePoints = nullptr;

            //Рандомная генерация точек для прямой
        if (std::rand() % 2 == 0) {
            p1 = {0.0, double(std::rand() % int(height))};
            p2 = {width, double(std::rand() % int(height))};
        } else {
            p1 = {double(std::rand() % int(width)), 0.0};
            p2 = {double(std::rand() % int(width)), height};
        }
        Line targetLine(p1, p2);

        Generator gen(width, height, seed);
        linePoints = gen.generateLine(linePointCount, targetLine, deviation, onscreenCount);
        noisePoints = gen.generateNoise(noisePointCount);

        saveLinePoints("./data/line_points.txt", linePoints, onscreenCount, width, height, deviation, targetLine);
        saveNoisePoints("./data/noise_points.txt", noisePoints, noisePointCount);
        ransac = mergeRANSAC(linePoints, linePointCount, noisePoints, noisePointCount, totalPoints);

        delete[] linePoints;
        delete[] noisePoints;
    }

    start = MPI_Wtime();

    MPI_Bcast(&totalPoints, 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Bcast(ransac, totalPoints * sizeof(Point), MPI_BYTE, 0, MPI_COMM_WORLD);

    srand(seed + rank * 2005);

    int localIterations = 0;
    if (rank < (iterations % size)){
	 	localIterations = iterations / size + 1;
	}
    else{
	 	localIterations = iterations / size;
    }

    bestLine = RANSAC(ransac, totalPoints, localIterations, deviation, inlayers);

    if (rank != 0){
        MPI_Send(&inlayers, 1, MPI_INT, 0, 111, MPI_COMM_WORLD);
        MPI_Send(&bestLine, sizeof(Line), MPI_BYTE, 0, 222, MPI_COMM_WORLD);
    }
    else{
        for (int i = 1; i < size; i++){
            int tempinlayers = 0;
            Line templine({0,0},{0,0});

            MPI_Recv(&tempinlayers,1, MPI_INT, i, 111, MPI_COMM_WORLD, &stat);
            MPI_Recv(&templine, sizeof(Line), MPI_BYTE, i, 222, MPI_COMM_WORLD, &stat);

            if (tempinlayers > inlayers){
                inlayers = tempinlayers;
                bestLine = templine;
            }
        }
        saveResultLine("./data/result_line.txt", bestLine, inlayers);
    }

    finish = MPI_Wtime();

    if (rank == 0){
        std::cout << "Время работы: " << finish - start << std:: endl;
    }
    
    delete[] ransac;
    MPI_Finalize();
}