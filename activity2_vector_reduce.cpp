#include <mpi.h>
#include <iostream>
#include <cstdlib>
#include <time.h>
#include <chrono>

using namespace std::chrono;
using namespace std;

void randomVector(int vector[], int size) {
    for (int i = 0; i < size; i++) {
        vector[i] = rand() % 100;
    }
}

int main(int argc, char** argv) {
    int numtasks, rank;
    unsigned long size = 100000000;
    int elements_per_proc;
    
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    
    elements_per_proc = size / numtasks;
    
    int *v1 = nullptr, *v2 = nullptr, *v3 = nullptr;
    int *local_v1, *local_v2, *local_v3;
    
    local_v1 = (int*)malloc(elements_per_proc * sizeof(int));
    local_v2 = (int*)malloc(elements_per_proc * sizeof(int));
    local_v3 = (int*)malloc(elements_per_proc * sizeof(int));
    
    auto start = high_resolution_clock::now();
    
    if (rank == 0) {
        v1 = (int*)malloc(size * sizeof(int));
        v2 = (int*)malloc(size * sizeof(int));
        v3 = (int*)malloc(size * sizeof(int));
        
        srand(time(0));
        randomVector(v1, size);
        randomVector(v2, size);
    }
    
    MPI_Scatter(v1, elements_per_proc, MPI_INT, local_v1, elements_per_proc, MPI_INT, 0, MPI_COMM_WORLD);
    MPI_Scatter(v2, elements_per_proc, MPI_INT, local_v2, elements_per_proc, MPI_INT, 0, MPI_COMM_WORLD);
    
    // Perform local vector addition
    for (int i = 0; i < elements_per_proc; i++) {
        local_v3[i] = local_v1[i] + local_v2[i];
    }
    
    MPI_Gather(local_v3, elements_per_proc, MPI_INT, v3, elements_per_proc, MPI_INT, 0, MPI_COMM_WORLD);
    
    // Calculate local sum
    long long local_sum = 0;
    for (int i = 0; i < elements_per_proc; i++) {
        local_sum += local_v3[i];
    }
    
    // Use MPI_Reduce to calculate total sum
    long long total_sum = 0;
    MPI_Reduce(&local_sum, &total_sum, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);
    
    auto stop = high_resolution_clock::now();
    
    if (rank == 0) {
        auto duration = duration_cast<microseconds>(stop - start);
        cout << "MPI Vector Addition with Reduce - Time taken: " << duration.count() << " microseconds" << endl;
        cout << "Total sum of all elements in v3: " << total_sum << endl;
        
        free(v1);
        free(v2);
        free(v3);
    }
    
    free(local_v1);
    free(local_v2);
    free(local_v3);
    
    MPI_Finalize();
    return 0;
}