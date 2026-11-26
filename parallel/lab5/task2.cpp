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
        int** a = new int* [size-1];
        for (int i = 0; i < size-1; i++)
            a[i] = new int[size-1];
       
        for (int i = 0; i < size-1; ++i) {
            MPI_Recv(a[i], size-1, MPI_INT, i+1, 111, MPI_COMM_WORLD, &stat);
        }

        cout << "\nrank" << rank << ": " << endl;
        for (int i = 0; i < size-1; ++i) {
            for (int j = 0; j < size-1; ++j) {
                cout << a[i][j] << " ";
            }
            cout << endl;
        }

        for (int i = 0; i < size-1; ++i) delete[] a[i];
        delete[] a;
    }
    else {
        int* b = new int[size-1];
        for (int i = 0; i < size-1; ++i) 
            b[i] = rank*10+i; 
        int s = 0;
        for (int i = 0; i < 1000000 * rank; i++)  s += 1;
        cout << "rank" << rank << ": ";
        for (int i = 0; i < size-1; ++i) {
            cout << b[i] << " ";
        }
        cout << endl;
        MPI_Send(b, size-1, MPI_INT, 0, 111, MPI_COMM_WORLD);

        delete[] b;
    }
    MPI_Finalize();
}