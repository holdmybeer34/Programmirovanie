#include <iostream> 
#include "mpi.h"
#include <ctime>

using namespace std;

int main(int argc, char** argv) {
    
    MPI_Init(&argc, &argv);
    MPI_Status stat;
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    srand(time(NULL) + rank);

    if (rank == 0){  
        int count;
       
        int** collect = new int* [size];

        int* counts = new int[size];
        for (int i = 0; i < size; i++) {
            collect[i] = nullptr;
            counts[i] = 0;
        }
  
        for (int i = 1; i < size; i++){
            MPI_Probe(MPI_ANY_SOURCE, 777, MPI_COMM_WORLD, &stat);
            int source = stat.MPI_SOURCE;
            MPI_Get_count(&stat, MPI_INT, &count);
            collect[source] = new int[count];      
            counts[source] = count;
            MPI_Recv(collect[source], count, MPI_INT, stat.MPI_SOURCE, 777, MPI_COMM_WORLD, &stat);  
        }
        
        cout << "\nrank0:";
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < counts[i]; j++) {
                cout << collect[i][j] << " ";
            }
            cout << endl;
        }

        for (int i = 1; i < size; i++) {
            delete[] collect[i];
        }
        delete[] collect;
        delete[] counts;
    } 
    else{
        int sizeArray = 1 + rand() % size;

        int* sender = new int[sizeArray];
        for (int i = 0; i < sizeArray; i++)
           sender[i] = rank;

        cout << "rank" << rank << ": ";
        for (int i = 0; i < sizeArray; i++) 
            cout << sender[i] << " ";
        cout << endl;
        
        MPI_Send(sender, sizeArray, MPI_INT, 0, 777, MPI_COMM_WORLD);
        int sum = 0;
        for (int i = 0; i < 1000000 * rank; i++)  sum += 1;
        
        delete[] sender;
    }
    MPI_Finalize();
}