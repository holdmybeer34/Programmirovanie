#include <iostream>
#include "mpi.h"
#include <ctime>
using namespace std;

int main(int argc, char* argv[]){
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    srand(time(NULL) + rank * 1000);

    int a = 0;
    int b = rand() % 100;

    MPI_Barrier(MPI_COMM_WORLD);
    cout << "rank" << rank << ": " << b << endl;
    MPI_Barrier(MPI_COMM_WORLD);

    MPI_Reduce(&b, &a, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);

    if (rank == 0) cout << "max: " << a << endl;

    MPI_Finalize();
    return 0;
}