#include <iostream>
#include "mpi.h"
using namespace std;

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    MPI_Status stat;
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int buf = 0;

    if (rank % 2 == 0) {
        // Первое кольцо: четные процессы
        int next = (rank + 2) % size;
        int prev = (rank - 2 + size) % size;

        MPI_Sendrecv(&rank, 1, MPI_INT, next, 0, &buf, 1, MPI_INT, prev, 0, MPI_COMM_WORLD, &stat);

        cout << "[Четное кольцо] Процесс " << rank
             << " -> " << next << ", принял от " << prev
             << " значение " << buf << endl;
    } else {
        // Второе кольцо: нечетные процессы
        int next = (rank + 2) % size;
        int prev = (rank - 2 + size) % size;

        MPI_Sendrecv(&rank, 1, MPI_INT, next, 1, &buf, 1, MPI_INT, prev, 1, MPI_COMM_WORLD, &stat);

        cout << "[Нечетное кольцо] Процесс " << rank
             << " -> " << next << ", принял от " << prev
             << " значение " << buf << endl;
    }
    
    MPI_Finalize();
}