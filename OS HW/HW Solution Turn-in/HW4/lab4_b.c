#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int subroutines(void) {
	pid_t pid;
	
	// Step 1 create first child
	pid = fork();
	if (pid < 0) {
		// return negative if error
		return -1;
	}
	
	// Step 2, return Child 1 so it doesn't fork in future
	if(pid == 0){
		// Since when child fork it get a 0 from the fork()
		return 1;
	}
	
	// Step 3, create another child from parent
	pid = fork();
	if (pid < 0) {
		return -1;
	}
	
	// step 4, go to the child like last time, but instead of returning it we fork it from there to create children
	if(pid == 0){
		pid = fork();
		if (pid < 0) {
			return -1;
		}
		// This is now Node 2 with a non-0 pid
		
		// And Node 3 would be pid 0 because it is the children of the previous fork
		if(pid == 0){
			return 3;
		}
		// Child 2 return
		return 2;
	}
	// Step 5 only original parent and create child 4
	pid = fork();
	if (pid < 0) {
		return -1;
	}
	
	if (pid == 0) {
		return 4;
	}
	return 0;
}

int main(void) {
    int node = subroutines();

    if (node >= 0) {
        printf("This is Node: %d, PID: %d, Parent PID: %d\n", node, getpid(), getppid());
    }
	// The line that guarenteed all the children are finished before a node is finished
    while (wait(NULL) > 0){}

    if (node < 0) {
		// an error occured, prob fork failed
        return 1;
    }

    return 0;
}
