#include <mpi.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char** argv) {
    int numtasks, rank;
    char message[] = "Hello World!";
    char recv_message[20];
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    if (rank == 0) { // Master process
        printf("Master process sending message to %d workers\n", numtasks - 1);
        for (int i = 1; i < numtasks; i++) {
            MPI_Send(message, strlen(message) + 1, MPI_CHAR, i, 0, MPI_COMM_WORLD);
        }
    } else { // Worker processes
        MPI_Recv(recv_message, 20, MPI_CHAR, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("Worker %d received: %s\n", rank, recv_message);
    }
    
    MPI_Finalize();
    return 0;
}