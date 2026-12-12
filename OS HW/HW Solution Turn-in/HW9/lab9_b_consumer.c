#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include <time.h>
#include <fcntl.h>
#include <stdatomic.h>

#define BUF_SZ 5

#define SHM_NAME "/lab9_shm"

static int n = 1;

struct SharedBuffer {
    float values[BUF_SZ];
    atomic_int head;
    atomic_int tail;
};

int main(int argc, char *argv[]) {
	// Check if input arg is correct
	if(argc != 3){
		printf("Incorrect amount of argument inputed\n");
		return 1;
	}
	
	// take input into n and d
	n = atoi(argv[1]);
    double d = atof(argv[2]);
    
    // requirement in the question
    if (n <= 1) {
		printf("n required be a positive integer greater than 1.\n");
		return 1;
	}
	
	// Creating the initial using the ascii of my name
	float init_value = 'L' + 'W' / 10.0;
	
	size_t buffer_bytes = BUF_SZ * sizeof(double);
	
	// Consumer instead of parent reading child using named memory instead of anonymous
	int fd = shm_open(SHM_NAME, O_RDWR, 0);
	if (fd == -1) {
		perror("shm_open");
		return 1;
	}
	
	struct SharedBuffer *shared = mmap(NULL, buffer_bytes, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	
	if (shared == MAP_FAILED) {
		perror("mmap");
		close(fd);
		return 1;
	}
	close(fd);

	float *shared_buf = shared->values;
	atomic_int *head = &shared->head;
	atomic_int *tail = &shared->tail;
	
	
	// remove the check parent structure
	printf("Consumer:\n");
	printf("Shared buffer is at address: %p\n", (void *)shared_buf);
    printf("Address of n is at: %p\n", (void *)&n);
	printf("The arithmetic sequence of length %d starting from %g with increment of %g is:\n", n, init_value, d);
	fflush(stdout);
	// receiving the arith sequence
	for (int i = 0; i < n; i++) {
		// While buffer is empty, loop
		while (*tail == *head) {
		}
		
		float next_value = shared_buf[*head];
		
		// increment head and mod it so it loops back
		*head = (*head + 1) % BUF_SZ;
		
		printf("%g ", next_value);
		fflush(stdout);
	}
	printf("\n");
	
	if (shm_unlink(SHM_NAME) == -1){
		// clean up
		perror("shm_unlink");
		return 1;
	}
	return 0;
}
