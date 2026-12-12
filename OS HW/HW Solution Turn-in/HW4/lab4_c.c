#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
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
    if (n <= 0) {
		printf("n required be a positive integer.\n");
		return 1;
	}
    
    // Create the child process
    pid_t pid = fork();
    if(pid < 0){
		printf("Fork error");
		return 1;
	}
	
	// If child process reach here
	if(pid == 0){
		printf("Child Process print:\n");
		for(int i = 0; i < n; i++){
			double result = i * d;
			printf(" %g",result);
		}
		printf("\n");
		return 0;
	}
	
	//only the parent pid > 0 reach here
	waitpid(pid, NULL, 0);
	printf("Parent Process print:\n");
	for(int i = n; i < (n+3); i++){
		double result = i * d;
		printf(" %g",result);
	}
	printf("\n");
	
	return 0;
}

