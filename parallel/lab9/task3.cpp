#include "mpi.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[])
{
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n;
    if (rank == 0){
        cout << "Введите n: ";
        cin >> n;
        cout << endl;
    }
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    int** array0 = new int* [2 * size];
    array0[0] = new int[n * 2 * size];

    for (int i = 1; i < 2 * size; i++)
        array0[i] = array0[i - 1] + n;

    int** arrayn = new int* [2];
    arrayn[0] = new int[n * 2];

    for (int i = 1; i < 2; i++)
        arrayn[i] = arrayn[i - 1] + n;

    for (int i = 0; i < 2; i++)
        for (int j = 0; j < n; j++)
            arrayn[i][j] = rank;

    MPI_Gather(*arrayn, 2 * n, MPI_INT, *array0, 2 * n, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        cout << "rank " << rank << " array:" << endl;
        for (int i = 0; i < 2 * size; i++)
        {
            for (int j = 0; j < n; j++)
                cout << array0[i][j] << " ";
            cout << endl;
        }
    }

    delete[] arrayn[0];
    delete[] arrayn;
    delete[] array0[0];
    delete[] array0;
    MPI_Finalize();
    return 0;
}