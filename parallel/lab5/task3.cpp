#include <iostream> 
#include "mpi.h"

using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    MPI_Status stat;
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int n;
    n = (size-1)*3;

    if (rank == 0) {
        int* array = new int[n*n];
        int** a = new int* [n];
        for (int i = 0; i < n; i++)
            a[i] = &array[i*n];

        for (int i = 1; i < size; ++i){
            int h = (i - 1) * 3;
            MPI_Recv(a[h], 3*n, MPI_INT, i, 111, MPI_COMM_WORLD, &stat);
        }

        cout << "rank0:" << " " << endl;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cout << a[i][j] << " ";
            }
            cout << endl;
        }

        delete[] a;
        delete[] array;
    }
    else {
        int* array = new int[3*n];
        int** b = new int* [3];
        for (int i = 0; i < 3; ++i){
            b[i] = &array[i*n];
        }
        
        cout << "rank" << rank << ": " << endl;
        for (int i = 0; i < 3; ++i){
            for (int j = 0; j < n; ++j){
                b[i][j] = ((rank - 1) * 3 + i) * 10 + j;
                cout << b[i][j] << " ";
            }
            cout << endl;
        }
        cout << endl;
            
        MPI_Send(b[0], 3*n, MPI_INT, 0, 111, MPI_COMM_WORLD);

        delete[] b;
        delete[] array;
    }
    MPI_Finalize();
}