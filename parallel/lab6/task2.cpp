#include <iostream>
#include <iomanip>   
#include "mpi.h"

using namespace std;
int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Status stat;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    double start;
    double finish;
    double sum = 0;
   
    if (rank == 0){
        cout << "number         " << " sum           " << "  time" << endl;

            int limit = 100000;
            int chunk = 1000000 / size;
            int left = 1000000 % size;
            int zeroCount = chunk + left;

            start = MPI_Wtime();

            for (int i = 1; i < size; i++){
                MPI_Send(&chunk, 1, MPI_INT, i, 111, MPI_COMM_WORLD);
                MPI_Send(&left, 1, MPI_INT, i, 222, MPI_COMM_WORLD);
            }

            for (int j = 0; j < zeroCount; ++j){
               sum += 1.0 / (1.0 + j);
            }

            for (int k = 1; k < size; k++){
                double add;
                MPI_Recv(&add, 1, MPI_DOUBLE, MPI_ANY_SOURCE, 333,MPI_COMM_WORLD, &stat);
                sum += add;
            }

            finish = MPI_Wtime();

            cout << right <<  limit << "            " << sum << "         " << finish - start << endl;
    }
    else {
            int chunkNZ;
            int leftNZ;
            MPI_Recv(&chunkNZ, 1, MPI_INT, 0, 111, MPI_COMM_WORLD, &stat);
            MPI_Recv(&leftNZ, 1, MPI_INT, 0, 222, MPI_COMM_WORLD, &stat);

            int startNZ = chunkNZ + leftNZ + (rank - 1) * chunkNZ;
            int count = chunkNZ;
            double addSum = 0.0;

            for (int j = startNZ; j < startNZ + count; ++j){
                addSum += 1.0 / (1.0 + j);
            }

            MPI_Send(&addSum, 1, MPI_DOUBLE, 0, 333, MPI_COMM_WORLD);
    }
    MPI_Finalize();
}