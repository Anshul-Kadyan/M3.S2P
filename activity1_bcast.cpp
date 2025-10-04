#include <mpi.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char** argv) {
    int numtasks, rank;
    char message[20];
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    if (rank == 0) { // Master process
        strcpy(message, "Hello World!");
        printf("Master broadcasting message to %d workers\n", numtasks - 1);
    }
    
    MPI_Bcast(message, 20, MPI_CHAR, 0, MPI_COMM_WORLD);
    
    if (rank != 0) { // Worker processes
        printf("Worker %d received: %s\n", rank, message);
    }
    
    MPI_Finalize();
    return 0;
}