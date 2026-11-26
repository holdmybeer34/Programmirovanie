#include "mpi.h"
#include "iostream"

using namespace std;

int main(int argc, char* argv[])
{
	int rank;
	int size;
	int n;
	MPI_Init(&argc, &argv);
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);
	MPI_Comm_size(MPI_COMM_WORLD, &size);

	if (rank == 0){
        cout << "Введите n: ";
        cin >> n;
    }

	MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

	int rows = 0;
	if (rank < (n % size)) {
		rows = n / size + 1;
	}
	else {
		rows = n / size;
	}

	int** b = new int* [rows > 0 ? rows : 1];
	b[0] = new int[(rows > 0 ? rows : 1) * n];

	for (int i = 1; i < rows; i++)
		b[i] = b[i - 1] + n;

	for (int i = 0; i < rows; i++)
		for (int j = 0; j < n; j++)
			b[i][j] = 0;

	int** a = new int* [n];
	a[0] = new int[n * n];
	for (int i = 1; i < n; i++)
		a[i] = a[i - 1] + n;

	if (rank == 0){
		for (int i = 0; i < n; i++)
			for (int j = 0; j < n; j++)
				a[i][j] = i * 10 + j;
	}

	int* bl = new int[size];
	int* ds = new int[size];

	for (int i = 0; i < size; i++) {
		bl[i] = (n / size + (i < n % size)) * n;
		ds[i] = (i * (n / size) + (i < n % size ? i : n % size)) * n;
	}

	MPI_Scatterv(*a, bl, ds, MPI_INT, *b, rows * n, MPI_INT, 0, MPI_COMM_WORLD);
	int s = 0;
	for (int i = 0; i < 1000000 * rank; i++)  s += 1;

	cout << "rank" << rank << ": " << endl;

	for (int i = 0; i < rows; i++){
		for (int j = 0; j < n; j++)
			cout << b[i][j] << " ";
		cout << endl;
	}
	cout << endl;

	delete[] b[0];
	delete[] b;
	delete[]a[0];
	delete[]a;
	delete[]bl;
	delete[]ds;

	MPI_Finalize();
	return 0;
}