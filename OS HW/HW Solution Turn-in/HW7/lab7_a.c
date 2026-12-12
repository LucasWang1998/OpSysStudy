#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <semaphore.h>
#include <pthread.h>
#include <sys/wait.h>
#include <unistd.h>

#define NUM_POINTS 1000000
// Macro for total number of thread
#define NUM_THREADS 4

// static variable for file scope pointer to shared between threads
static int *count;
static sem_t *lock;

static void *compute_area(void *arg) {
	// pass in the seed for the thread and use them for the rand_r
    unsigned int rand_state = *(unsigned int *)arg;

	// repeat this for the defined times as sample
    for (int i = 0; i < NUM_POINTS; i++) {
        // Generate the coordinate useing the seed passed in
        double x = 2.0 * rand_r(&rand_state) / RAND_MAX - 1.0;
        double y = 2.0 * rand_r(&rand_state) / RAND_MAX - 1.0;

        // Checking if the coord is within circle using math given in Assignment
        // Since 1 = 1^2 so we can ignore the sqr root given in the assignment
        if (x * x + y * y <= 1.0) {
			// Aquire the lock, only if it is within the circle
            if (sem_wait(lock) == -1) {
				// slightly different from lecture, also check if the blocking mechanism of the semaphore didn't fail
                exit(EXIT_FAILURE);
            }
            
            // Each thread immedietly update as required
            (*count)++;
            
            // let go of the lock
            if (sem_post(lock) == -1) {
                exit(EXIT_FAILURE);
            }
        }
    }
    return NULL;
}

int main(void)
{
	// Create the shared variable counter for count of points inside the circle
    count = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
                      MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (count == MAP_FAILED) {
        perror("mmap on count");
        return 1;
    }
    *count = 0;

    // Create the shared synchronization primitive semaphore that protect the critical region
    lock = mmap(NULL, sizeof(sem_t), PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (lock == MAP_FAILED) {
        perror("mmap on lock");
        return 1;
    }

    // Share across processes and start with one permit like shown in man page
    if (sem_init(lock, 1, 1) == -1) {
        perror("sem_init on lock");
        return 1;
    }

	// Fork for the child process, clean up early if failed
    pid_t pid = fork();
	if (pid < 0) {
		perror("fork");
		sem_destroy(lock);
		return 1;
	}
	
	// Each thread is required to have its own set of random number
	// Making seed 1 and 3 for parent and child, the + 1 for their worker
	unsigned int main_seed;
	if (pid == 0) {
		main_seed = 3u;
	} else {
		main_seed = 1u;
	}
    unsigned int worker_seed = main_seed + 1u;
	
	// create the worker like the lecture, and tell it to run compute area
	pthread_t worker;
    if (pthread_create(&worker, NULL, compute_area, &worker_seed) != 0) {
        return 1;
    }

    // The original thread also samples while the new worker runs.
    compute_area(&main_seed);

	// worker are waited to be finished
    if (pthread_join(worker, NULL) != 0) {
        return 1;
    }

	// child returns 
    if (pid == 0) {
        return 0;
    }

    // Worker and child all return, only parents reach here and wait for child to finish
    if (waitpid(pid, NULL, 0) == -1) {
        return 1;
    }

	// The square is -1 to 1 so length of 2, so 2.0 * 2 = 4.0
	// 2 process each with 2 thread, so 2 * 2 = 4
	// the formula is Area size * (ratio of how many point landed in circle)
    double estimate = 4.0 * (1.0 * (*count) / (NUM_THREADS * NUM_POINTS));
    printf("Estimated area: %.10f\n", estimate);

	// clean up
    sem_destroy(lock);
    munmap(lock, sizeof(sem_t));
    munmap(count, sizeof(int));
    return 0;
}

