#include <iostream>
#include "mpi.h"
#include <ctime>

using namespace std;

int main(int argc, char* argv[])
{
	MPI_Init(&argc, &argv);
    int rank, size;
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &size);
	srand(time(NULL) ^ rank * 1000);

    int n;

	if (rank == 0){
        cout << "Введите n: ";
        cin >> n;
    }
	MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

	int* b = new int[2 * n];
	int* a = new int[2 * n * size];

	for (int i = 0; i < 2 * n * size; ++i) {
		a[i] = rand() % 10;
	}

	int* rc = new int[size];
	for (int i = 0; i < size; i++)
		rc[i] = n * 2;

	MPI_Reduce_scatter(a, b, rc, MPI_INT, MPI_SUM, MPI_COMM_WORLD);

	cout << "rank: " << rank << " b= ";
	for (int i = 0; i < 2 * n; ++i) {
		cout << b[i] << " ";
	}
	cout << endl;

	delete[] a;
	delete[] b;
	delete[] rc;

	MPI_Finalize();
	return 0;
}