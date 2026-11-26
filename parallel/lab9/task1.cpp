#include "mpi.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[])
{
	MPI_Init(&argc, &argv);
    int rank, size;
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &size);

	int* array0 = new int[3 * (size - 1)];
	int* arrayn = new int[3];
	for (int i = 0; i < 3; ++i){
        arrayn[i] = rank;
    }
    
	int* bl = new int[size];
	int* ds = new int[size];

	for (int i = 0; i < size; i++){
		if (i == 0) {
			bl[i] = 0;
			ds[i] = 0;
		}
		else {
			bl[i] = 3;
			ds[i] = ds[i - 1] + bl[i - 1];
		}
	}

	MPI_Gatherv(arrayn, 3, MPI_INT, array0, bl, ds, MPI_INT, 0, MPI_COMM_WORLD);

	if (rank == 0){
		cout << "array:" << endl;;
		for (int i = 0; i < 3 * (size - 1); ++i) cout << array0[i] << " ";
	}

    delete[] arrayn;
    delete[] array0;
    delete[] bl;
    delete[] ds;
    MPI_Finalize();
	return 0;
}