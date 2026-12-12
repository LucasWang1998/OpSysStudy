#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

#include <pthread.h>
// Copied from HW 5 because this is a variation of it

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
	
	size_t buffer_bytes = BUF_SZ * sizeof(float);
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
	
	// Creating and mapping the lock
	pthread_mutex_t *lock = mmap(NULL, sizeof(pthread_mutex_t),PROT_READ | PROT_WRITE,
                             MAP_SHARED | MAP_ANONYMOUS, -1, 0);
	
	if (lock == MAP_FAILED) {
		perror("mmap on lock");
		return 1;
	}

	//Mapping the shared Condition Variable
	pthread_cond_t *not_empty = mmap(NULL, sizeof(pthread_cond_t), PROT_READ | PROT_WRITE,
                          MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    
    if (not_empty == MAP_FAILED) {
		perror("mmap on empty_count pointer");
		return 1;
	}
    
    // Trying a different way of using size of                      
    pthread_cond_t *not_full  = mmap(NULL, sizeof *not_full , PROT_READ | PROT_WRITE,
                          MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    
    
	if (not_full == MAP_FAILED) {
		perror("mmap on full_count pointer");
		return 1;
	}
	
	int *item_count = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
                         MAP_SHARED | MAP_ANONYMOUS, -1, 0);
                         
    if (item_count == MAP_FAILED) {
		perror("mmap on item_count pointer");
		return 1;
	}
	*item_count = 0;
	
	//Initialize all the mutex lock and condition variable
	
	pthread_mutexattr_t mutex_attr;
	// set up the attribute for mutex
	pthread_mutexattr_init(&mutex_attr);
	pthread_mutexattr_setpshared(&mutex_attr, PTHREAD_PROCESS_SHARED);
	// init mutex lock using the attribute
	pthread_mutex_init(lock, &mutex_attr);
	// clean up
	pthread_mutexattr_destroy(&mutex_attr);
	
	//set up attribute
	pthread_condattr_t cond_attr;
	pthread_condattr_init(&cond_attr);
	pthread_condattr_setpshared(&cond_attr, PTHREAD_PROCESS_SHARED);
	// The producer and consumer wait on
	pthread_cond_init(not_empty, &cond_attr);
	pthread_cond_init(not_full, &cond_attr);  
	pthread_condattr_destroy(&cond_attr);
	
	
	
	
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
			
			// Wait for an empty slot
			pthread_mutex_lock(lock);
			while (*item_count == BUF_SZ) {
				pthread_cond_wait(not_full, lock);
			}
			
			float next_value = init_value + ( i * d ) ;
			shared_buf[*tail] = next_value;
			
			// increment tail and mod it so it loops back
			*tail = (*tail + 1) % BUF_SZ;
			
			// Post the signal to parent and unlock
			(*item_count)++;
			pthread_cond_signal(not_empty);
			pthread_mutex_unlock(lock);
			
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
		
		// Wait for there be something to receives
		pthread_mutex_lock(lock);
		while (*item_count == 0) {
			pthread_cond_wait(not_empty, lock);
		}
		
		float next_value = shared_buf[*head];
		
		// increment head and mod it so it loops back
		*head = (*head + 1) % BUF_SZ;
		
		// Signal child to go in and unlock
		(*item_count)--;
		pthread_cond_signal(not_full);
		pthread_mutex_unlock(lock);
		
		printf("%g ", next_value);
		fflush(stdout);
	}
	printf("\n");
	
	// wait for child to finish then finish
	if (waitpid(pid, NULL, 0) == -1) {
		perror("Fail to wait for child");
		// If failed to wait somehow then let child still use it
		return 1;
	}
	
	
	// destroy mutex after its done
	pthread_cond_destroy(not_empty);
	pthread_cond_destroy(not_full);
	pthread_mutex_destroy(lock);
	
	return 0;
}
