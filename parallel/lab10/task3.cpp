#include "mpi.h"
#include "iostream"
#include <unistd.h>

using namespace std;

int main(int argc, char* argv[])
{
	MPI_Init(&argc, &argv);
    int rank, size;
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &size);

    int** a = new int* [2 * size];

	a[0] = new int[2 * size * size];
	for (int i = 1; i < 2 * size; i++)
		a[i] = a[i - 1] + size;

	if (rank == 0)
	{
		for (int i = 0; i < 2 * size; i++) {
			for (int j = 0; j < size; j++) {
				a[i][j] = i * 10 + j;
			}
		}
	}

    int** b = new int* [2];

	b[0] = new int[2 * size];
	for (int i = 1; i < 2; i++)
		b[i] = b[i - 1] + size;

	MPI_Scatter(*a, 2 * size, MPI_INT, *b, 2 * size, MPI_INT, 0, MPI_COMM_WORLD);

    usleep(1000);
	cout << "rank" << rank << " : " << endl;
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < size; j++) {
			cout << b[i][j] << " ";
		}
		cout << endl;
	}
	cout << endl;

	delete[] b[0];
	delete[] b;
	delete[] a[0];
	delete[] a;

	MPI_Finalize();
	return 0;
}