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

	int** a = new int* [size];
	a[0] = new int[size * size];
	for (int i = 1; i < size; i++)
		a[i] = a[i - 1] + size;

	if (rank == 0){
		cout << "Матрица: " << endl;
		for (int i = 0; i < size; i++) {
			for (int j = 0; j < size; j++) {
				a[i][j] = i;
				cout << a[i][j] << " ";
			}
			cout << endl;
		}
        cout << endl;
	}

    int* b = new int[size - rank];

	int* bl = new int[size];
	int* ds = new int[size];

	for (int i = 0; i < size; i++)
		bl[i] = size - i;

	for (int i = 0; i < size; i++)
		ds[i] = i * size;

	MPI_Scatterv(*a, bl, ds, MPI_INT, b, size - rank, MPI_INT, 0, MPI_COMM_WORLD);

    usleep(1000);
	cout << "rank" << rank << " : ";
	for (int i = 0; i < size - rank; i++)
		cout << b[i] << " ";
	cout << endl;

	delete[]b;
	delete[]a[0];
	delete[]a;
	delete[]bl;
	delete[]ds;

	MPI_Finalize();
	return 0;
}