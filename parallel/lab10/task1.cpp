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

	int* b = new int[2];

	int* a = new int[2 * size];

	if (rank == 0) {
		for (int i = 0; i < 2 * size; i++) a[i] = i;
	}

	MPI_Scatter (a, 2, MPI_INT, b, 2, MPI_INT, 0, MPI_COMM_WORLD);

	cout << "rank" << rank << " : ";
	for (int i = 0; i < 2; i++)
		cout << b[i] << " ";
	cout << endl;

	delete[]a;
	delete[]b;

	MPI_Finalize();
	return 0;
}