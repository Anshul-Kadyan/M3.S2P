# SIT315 Seminar 7 - MPI Distributed Computing

## Group Members
[Add your group member names here]

## Activity 1 - MPI Communication

### Part 1: Master-Worker with Send/Recv
**File:** `activity1_send_recv.cpp`

Compilation:
```bash
mpic++ -o activity1_send_recv activity1_send_recv.cpp
```

Execution:
```bash
mpirun -np 4 ./activity1_send_recv
```

### Part 2: Broadcast Communication
**File:** `activity1_bcast.cpp`

Compilation:
```bash
mpic++ -o activity1_bcast activity1_bcast.cpp
```

Execution:
```bash
mpirun -np 4 ./activity1_bcast
```

## Activity 2 - Distributed Vector Addition

### Part 1: MPI Scatter/Gather
**File:** `activity2_vector_mpi.cpp`

Compilation:
```bash
mpic++ -o activity2_vector_mpi activity2_vector_mpi.cpp
```

Execution:
```bash
mpirun -np 4 ./activity2_vector_mpi
```

### Part 2: MPI with Reduce
**File:** `activity2_vector_reduce.cpp`

Compilation:
```bash
mpic++ -o activity2_vector_reduce activity2_vector_reduce.cpp
```

Execution:
```bash
mpirun -np 4 ./activity2_vector_reduce
```

## Performance Comparison

To compare performance between sequential, multi-threaded, and MPI versions:

1. **Sequential:** Use original `VectorAdd.cpp`
2. **Multi-threaded:** Use pthread/OpenMP versions from previous seminars
3. **MPI:** Use `activity2_vector_mpi.cpp` or `activity2_vector_reduce.cpp`

Run each version multiple times and record execution times for analysis.

## Key MPI Functions Used

- `MPI_Comm_rank()`: Get process rank
- `MPI_Send()`: Send message to specific process
- `MPI_Recv()`: Receive message from specific process
- `MPI_Bcast()`: Broadcast message to all processes
- `MPI_Scatter()`: Distribute data chunks to processes
- `MPI_Gather()`: Collect data from all processes
- `MPI_Reduce()`: Perform reduction operation across processes