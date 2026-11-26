#include "mpi.h"
#include <iostream>
using namespace std;

int main(int argc, char* argv[])
{  
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int** arrayn = new int* [2];
    arrayn[0] = new int[size * 2];

    for (int i = 1; i < 2; i++)
        arrayn[i] = arrayn[i - 1] + size;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < size; j++) {
            if (j<rank+1) arrayn[i][j] = rank;
            else arrayn[i][j] = 0;
        }
    }

    int** array0 = new int* [2 * size];
    array0[0] = new int[size * 2 * size];

    for (int i = 1; i < 2 * size; i++)
        array0[i] = array0[i - 1] + size;
    for (int i = 0; i < 2 * size; i++) {
        for (int j = 0; j < size; j++) {
            array0[i][j] = 0;
        }
    }

    MPI_Gather(*arrayn, 2 * size, MPI_INT, *array0, 2 * size, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        cout<<"rank "<< rank<<" array0:" << endl;
        for (int i = 0; i < 2 * size; i++)
        {
            for (int j = 0; j < size; j++)
               cout<<array0[i][j]<<" ";
            cout << endl;
        }
    }

    MPI_Finalize();

    delete[] array0[0];
    delete[] array0;
    delete[] arrayn[0];
    delete[] arrayn;
    
    return 0;
}