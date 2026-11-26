#include <iostream> 
#include "mpi.h"
using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    MPI_Status stat;
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        int** a = new int* [size];
        for (int i = 0; i < size; i++)
            a[i] = new int[size];
        
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j) {
                a[i][j] = i * 10 + j;
                cout << a[i][j] << " ";
            }
            cout << endl;
        }

        for (int i = 1; i < size; ++i) {
            MPI_Send(a[i], size, MPI_INT, i, 111, MPI_COMM_WORLD);
        }
        for (int i = 0; i < size; ++i) delete[] a[i];
        delete[] a;
    }
    else {
        int* b = new int[size];
        MPI_Recv(b, size, MPI_INT, 0, 111, MPI_COMM_WORLD, &stat);
        int s = 0;
        for (int i = 0; i < 1000000 * rank; i++)  s += 1;
        
        cout << "rank" << rank << ": ";
        for (int i = 0; i < size; ++i) {
            cout << b[i] << " ";
        }
        cout << endl;   
        delete[] b;
    }
    MPI_Finalize();
}