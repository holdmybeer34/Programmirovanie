#include <iostream>
#include <unistd.h>
#include "mpi.h"
using namespace std;

void dataSend(void* data, int count, MPI_Datatype type, int rank, int size, int iter){
    MPI_Status stat;

    if (rank < iter){
        if (rank + iter < size){
            MPI_Send(data, count, type, rank + iter, 111, MPI_COMM_WORLD);
        }
    }
    else if (rank < iter * 2){
        MPI_Recv(data, count, type, rank - iter, 111, MPI_COMM_WORLD, &stat);
    }
}

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    MPI_Status stat;
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    double start;
    double finish;
    int count;
    int n;

    if (rank == 0){
        cout << "Количество элементов: " << endl;
        cin >> count;
        cout << "Переменная: " << endl;
        cin >> n;
    }

    for (int i = 1; i < size; i *= 2){
        if (rank < i){
            if (rank + i < size){
                MPI_Send(&count, 1, MPI_INT, rank + i, 222, MPI_COMM_WORLD);
            }
        }
        else if (rank < i * 2){
            MPI_Recv(&count, 1, MPI_INT, rank - i, 222, MPI_COMM_WORLD, &stat);
        }
    }

    int* data = new int[count];
    
    if (rank == 0){
        for (int i = 0; i < count; i++)
        data[i] = n;
    }

    int a = 1;
    for (int i = 1; i < size; i *=2, a++){
        if (rank == 0){
            cout << "\nИтерация: " << a << endl;
        }

        start = MPI_Wtime();

        //MPI_Bcast(data, count, MPI_INT, 0, MPI_COMM_WORLD);
        dataSend(data, count, MPI_INT, rank, size, i);

        finish = MPI_Wtime();

        if (rank >= i && rank < i * 2){

        usleep(rank * 1000);

        cout << rank - i << " -> " << rank << " data= ";
        for(int j = 0; j < count; j++){
            cout << data[j] << " ";
        }
        cout << endl;
        }

        MPI_Barrier(MPI_COMM_WORLD);
    }

    if (rank == 0){
        cout << "\nВремя программы: " << finish - start;
    }

    MPI_Barrier(MPI_COMM_WORLD);

    delete[] data;
    MPI_Finalize();
}