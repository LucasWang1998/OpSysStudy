#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

#define BUF_SZ 5

int main(int argc, char *argv[]) {
	// Check if input arg is correct
	if(argc != 3){
		printf("Incorrect amount of argument inputed\n");
		return 1;
	}
	
	// take input into n and d
	int n = atoi(argv[1]);
    double d = atof(argv[2]);
    
    // requirement in the question
    if (n <= 1) {
		printf("n required be a positive integer greater than 1.\n");
		return 1;
	}
	
	// Creating the initial using the ascii of my name
	float init_value = 'L' + 'W' / 10.0;
	
	size_t buffer_bytes = BUF_SZ * sizeof(double);
	// Creating the shared memory, using the anonymous method, store the address returned
	float *shared_buf = mmap(NULL, buffer_bytes, PROT_READ | PROT_WRITE,
                         MAP_SHARED | MAP_ANONYMOUS, -1, 0);
                         
    if (shared_buf == MAP_FAILED) {
		perror("mmap on shared_buffer");
		return 1;
	}
	
	// Do the same for head and tail
	int *head = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
                         MAP_SHARED | MAP_ANONYMOUS, -1, 0);
                         
    if (head == MAP_FAILED) {
		perror("mmap on head pointer");
		return 1;
	}
	*head = 0;
	
	int *tail = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
                         MAP_SHARED | MAP_ANONYMOUS, -1, 0);
                         
    if (tail == MAP_FAILED) {
		perror("mmap on tail pointer");
		return 1;
	}
	*tail = 0;
	
	// Creating the child
	pid_t pid = fork();
	if (pid < 0) {
		perror("fork failed");
		return 1;
	}
	
	if (pid == 0) {
		// 0 is what return to child like previous assignement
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
	// Reach here and didn't return would mean its parent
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
	
	// wait for child to finish then finish
	waitpid(pid, NULL, 0);
	return 0;
}
