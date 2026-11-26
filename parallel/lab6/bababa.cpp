#include <iostream>
#include <mpi.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    double start, finish, sum;
    int limit = 1000000;

    std::cout << "  предел  " << "  сумма    " << " время" << std::endl;
        start = MPI_Wtime();
        sum = 0;
        for (int j = 0; j < limit; ++j) {
            sum += 1.0 / (1.0 + j);
        }
        finish = MPI_Wtime();
        std::cout << "  " << limit << "  " << sum << "  " << finish - start << std::endl;

    MPI_Finalize();
    return 0;
}