#include "mpi.h"
#include "iostream"

using namespace std;

int main(int argc, char* argv[])
{
	MPI_Init(&argc, &argv);
    int rank, size;
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Status stat;

	int* b = new int[(rank + 1) * 2];
	int* a = new int[size*(size+1)];

	if (rank == 0) {
		for (int i = 0; i < size * (size + 1); i++) a[i] = i;
	}

	int* RC = new int[size];
	int* ds = new int[size];
	for (int i = 0; i < size; i++){
		RC[i] = (i + 1) * 2;
		ds[i] = i*(i+1);
	}

	MPI_Scatterv(a, RC, ds, MPI_INT, b, (rank + 1) * 2, MPI_INT, 0, MPI_COMM_WORLD);

	cout << "rank" << rank << " : ";
	for (int i = 0; i < (rank + 1) * 2; i++)
		cout << b[i] << " ";
	cout << endl;

	delete[]a;
	delete[]b; 
    delete[] RC;
    delete[] ds;

	MPI_Finalize();
	return 0;
}