CC=gcc
MPICC=mpicc
CFLAGS=-O2 -Wall
OMPFLAGS=-fopenmp
PTHFLAGS=-pthread

SRC=src
BIN=bin

all: seq pthreads openmp mpi sort_seq sort_pthreads sort_openmp

seq:
	$(CC) $(CFLAGS) $(SRC)/mm_seq.c -o $(BIN)/mm_seq

pthreads:
	$(CC) $(CFLAGS) $(PTHFLAGS) $(SRC)/mm_pthreads.c -o $(BIN)/mm_pthreads

openmp:
	$(CC) $(CFLAGS) $(OMPFLAGS) $(SRC)/mm_openmp.c -o $(BIN)/mm_openmp

mpi:
	$(MPICC) $(CFLAGS) $(SRC)/mm_mpi.c -o $(BIN)/mm_mpi

sort_seq:
	$(CC) $(CFLAGS) $(SRC)/sort_seq.c -o $(BIN)/sort_seq

sort_pthreads:
	$(CC) $(CFLAGS) $(PTHFLAGS) $(SRC)/sort_pthreads.c -o $(BIN)/sort_pthreads

sort_openmp:
	$(CC) $(CFLAGS) $(OMPFLAGS) $(SRC)/sort_openmp.c -o $(BIN)/sort_openmp

clean:
	rm -f $(BIN)/*

