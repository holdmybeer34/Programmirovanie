#include <iostream>
#include "mpi.h"
#include <unistd.h>

using namespace std;

int main(int argc, char* argv[])
{
	MPI_Init(&argc, &argv);
	int rank, size;
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &size);

	int** a = nullptr;

	if (rank == 0){
		a = new int* [2 * size];
		a[0] = new int[size * (size + 1)];

		int step = 0;
		for (int i = 0; i < 2 * size; i++){
			a[i] = a[0] + step;
			step += (i / 2 + 1);
		}

		for (int i = 0; i < 2 * size; i++){
			for (int j = 0; j < i / 2 + 1; j++) {
				a[i][j] = i * 10 + j;
			}
		}
	}

	int** b = new int* [2];
	b[0] = new int[2 * (rank + 1)];
	b[1] = b[0] + (rank + 1);

	int* bl = new int[size];
	int* ds0 = new int[size];
    int* ds1 = new int[size];
	for (int i = 0; i < size; i++){
		bl[i] = i + 1;
		ds0[i] = i * (i + 1);
        ds1[i] = i * (i + 1) + (i + 1);
	}

	MPI_Scatterv((rank == 0) ? a[0] : nullptr, bl, ds0, MPI_INT, b[0], rank + 1, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatterv((rank == 0) ? a[0] : nullptr, bl, ds1, MPI_INT, b[1], rank + 1, MPI_INT, 0, MPI_COMM_WORLD);

	cout << "rank" << rank << ": " << endl;
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < rank + 1; j++){
			cout << b[i][j] << " ";
		}
		cout << endl;
	}
	cout << endl;
    MPI_Barrier(MPI_COMM_WORLD);

	delete[] b[0];
	delete[] b;
    if (rank == 0){
        delete[] a[0];
        delete[] a;
    }
	delete[] bl;
	delete[] ds0;
    delete[] ds1;

	MPI_Finalize();
	return 0;
}