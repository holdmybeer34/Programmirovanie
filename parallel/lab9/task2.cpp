#include "mpi.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[])
{
	MPI_Init(&argc, &argv);
    int rank;
	int size;
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &size);

    int* array0 = new int[size * (size + 1) / 2];
    for (int i = 0; i < size * (size + 1) / 2; i++){
        array0[i] = 0;
    }

	int* arrayn = new int[size - rank];
	for (int i = 0; i < size - rank; i++){
        arrayn[i] = rank;
    }
    
	int* bl = new int[size];
	int* ds = new int[size];

	for (int i = 0; i < size; i++)
		bl[i] = size - i;

	ds[0] = 0;
	for (int i = 1; i < size; i++){
		ds[i] = ds[i - 1] + bl[i - 1];
	}

	MPI_Gatherv(arrayn, size - rank, MPI_INT, array0, bl, ds, MPI_INT, 0, MPI_COMM_WORLD);

	if (rank == 0){
		cout << "rank " << rank << " array:\n";
		for (int i = 0; i < size * (size + 1) / 2; i++)
		{
			cout << array0[i] << " ";
		}
	}

	delete[] arrayn;
	delete[] array0;
	delete[] bl;
	delete[] ds;
	MPI_Finalize();
	return 0;
}