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
	
	// Producer instead of the child using named shared memory
	int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0600);
	if (fd == -1) {
		perror("shm_open");
		return 1;
	}
	if (ftruncate(fd, buffer_bytes) == -1) {
		perror("ftruncate");
		close(fd);
		shm_unlink(SHM_NAME);
		return 1;
	}
	
	struct SharedBuffer *shared = mmap(NULL, buffer_bytes, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (shared == MAP_FAILED) {
		perror("mmap");
		close(fd);
		// clean up on producer side only
		shm_unlink(SHM_NAME);
		return 1;
	}
	close(fd);

	float *shared_buf = shared->values;
	atomic_int *head = &shared->head;
	atomic_int *tail = &shared->tail;
	
	atomic_init(head, 0);
	atomic_init(tail, 0);
	printf("Shared buffer ready at producer\n");
	printf("Shared buffer is at address: %p\n", (void *)shared_buf);
    printf("Address of n is at: %p\n", (void *)&n);
	fflush(stdout);
	
	//remove the check for child structure
	srand(time(NULL));
	
	//making the arith sequence
	for (int i = 0; i < n; i++) {
		// While buffer is full, loop
		while (((*tail + 1) % BUF_SZ) == *head) {
		}
		
		float next_value = init_value + ( i * d ) ;
		shared_buf[*tail] = next_value;
		
		// increment tail and mod it so it loops back
		*tail = (*tail + 1) % BUF_SZ;
		
		// get a number between 0-6999
		int sleep_time = rand() % 7000;
		// usleep uses microsecond 
		usleep(sleep_time * 1000);

	}

	return 0;
}
