#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>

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
	
	// Creating the pipe
	int fd[2];
	pipe(fd);
	
	// Creating the child
	pid_t pid = fork();
	if (pid < 0) {
		perror("fork failed.");
		return 1;
	}
	
	if (pid == 0) {
		// 0 is what return to child like previous assignement
		srand(time(NULL));
		
		// Ordinary pipe is 1 directional, closing the output end because child is input only
		close(fd[0]);
		
		//making the arith sequence
		for (int i = 0; i < n; i++) {
			
			float next_value = init_value + ( i * d ) ;
			
			// write to the pipe, the address of my input, and length base on its type
			write(fd[1], &next_value, sizeof(float));
			
			// get a number between 0-6999
			int sleep_time = rand() % 7000;
			// usleep uses microsecond 
			usleep(sleep_time * 1000);

		}
		// close when I'm done
		close(fd[1]);
		return 0;
	}
	// Reach here and didn't return would mean its parent
	// Ordinary pipe is 1 directional, closing the input end because parent is output only
	close(fd[1]);
	printf("The arithmetic sequence of length %d starting from %g with increment of %g is:\n", n, init_value, d);
	fflush(stdout);
	// receiving the arith sequence
	for (int i = 0; i < n; i++) {
		
		float next_value;
		
		// read from the pipe, address of where to store ouput, size of the output base on type
		read(fd[0], &next_value, sizeof(float));
		
		printf("%g ", next_value);
		fflush(stdout);
	}
	printf("\n");
	
	// close pipe once done
	close(fd[0]);
	
	// wait for child to finish then finish
	waitpid(pid, NULL, 0);
	return 0;
}
