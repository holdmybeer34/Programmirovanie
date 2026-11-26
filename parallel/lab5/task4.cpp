#include <iostream> 
#include "mpi.h"

using namespace std;

int main(int argc, char** argv) {
    int n;
    MPI_Init(&argc, &argv);
    MPI_Status stat;
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    n = (size-1)*3;

    if (rank == 0) {
        int** a = new int* [n];
        for (int i = 0; i < n; i++)
            a[i] = new int[n];

        for (int i = 1; i < size; ++i) {
            for (int k = 0; k < 3; ++k) {
                int h = (i - 1) * 3 + k;
                MPI_Recv(a[h], n, MPI_INT, i, 111, MPI_COMM_WORLD, &stat);
            }
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cout << a[i][j] << " \t";
            }
            cout << endl;
        }
        
        for (int i = 0; i < n; ++i) delete[] a[i];
        delete[] a;
    }
    else {
        int** b = new int* [3];
        for (int i = 0; i < 3; i++)
            b[i] = new int[n];

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < n; ++j) {
                b[i][j] = rank * 100+i*10 + j;   
            }
        }

        for (int i = 0; i < 3; ++i)
            MPI_Send(b[i], n, MPI_INT, 0, 111, MPI_COMM_WORLD);
            
        int s = 0;
        for (int i = 0; i < 1000000 * rank; i++)  s += 1;

        cout << "rank: " << rank << " data: "<<endl;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < n; ++j) {
                       
            cout << b[i][j] << " ";
        }
            cout << endl;
        }
        cout << endl;
        for (int i = 0; i < 3; ++i) delete[] b[i];
        delete[] b;
    }
    MPI_Finalize();
}