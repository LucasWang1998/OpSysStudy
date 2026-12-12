#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/wait.h>
// Reused from hw 5
// Import mentioned in man page 
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080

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
	
	// Setting up the socket
	struct sockaddr_in serverAddress = {0};
	serverAddress.sin_family = AF_INET;
	serverAddress.sin_port = htons(PORT); //where port is 8080
	//AF_INET for IPv4
	inet_pton( AF_INET , "127.0.0.1", &serverAddress.sin_addr);
	
	// Creating the child
	pid_t pid = fork();
	if (pid < 0) {
		perror("fork failed.");
		return 1;
	}
	
	if (pid == 0) {
		// 0 is what return to child like previous assignement
		srand(time(NULL));
		
		// On the child end, create the client as producer
		int clientSocket = socket(AF_INET, SOCK_STREAM, 0);
		// checking return just like pid
		if (clientSocket < 0) {
			perror("socket failed.");
			return 1;
		}
		
		// casting the address pointer from the IPv4 to the generic one
		int connectResult = connect(clientSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress));
			
		// Client repeat to try connect to socket while waiting in between
		while (connectResult == -1) {
			close(clientSocket);
			// sleep for 100ms
			usleep(100000);
			
			//redo the client socket
			clientSocket = socket(AF_INET, SOCK_STREAM, 0);
			if (clientSocket < 0) {
				perror("socket failed.");
				return 1;
			}
			connectResult = connect(clientSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress));
			
		}
		
		//making the arith sequence
		for (int i = 0; i < n; i++) {
			
			float next_value = init_value + ( i * d ) ;
			
			// write to the socket, the address of my input, and length base on its type
			write(clientSocket, &next_value, sizeof(float));
			
			// get a number between 0-6999
			int sleep_time = rand() % 7000;
			// usleep uses microsecond 
			usleep(sleep_time * 1000);

		}
		// close when I'm done
		close(clientSocket);
		return 0;
	}
	
	// Reach here and didn't return would mean its parent
	// On parent's end, create the server consumer
	int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
	if (serverSocket == -1) {
		perror("socket failed");
		return 1;
	}
	
	// bind the server to the socket
	int bindResult = bind(serverSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress));
	// uses the same perror as socket, instead of the while loop check that client uses
	if (bindResult == -1) {
		perror("bind failed");
		close(serverSocket);
		return 1;
	}
	
	srand(time(NULL));
	// random % 4 for 0-3, +3 to make 3-6
	int serverWait = 3 + rand() % 4;
	sleep(serverWait);
	
	
	// listen to socket for connection
	int listenResult = listen(serverSocket, 1);
	if (listenResult == -1) {
		perror("listen failed");
		close(serverSocket);
		return 1;
	}
	
	// accept that request to connect
	// Null for no need of client address and address length
	int connectionSocket = accept(serverSocket, NULL, NULL);
	if (connectionSocket == -1) {
		perror("accept failed");
		close(serverSocket);
		return 1;
	}
	
	printf("The arithmetic sequence of length %d starting from %g with increment of %g is:\n", n, init_value, d);
	fflush(stdout);
	// receiving the arith sequence
	for (int i = 0; i < n; i++) {
		
		float next_value;
		
		// read from the socket, address of where to store ouput, size of the output base on type
		read(connectionSocket, &next_value, sizeof(float));
		
		printf("%g ", next_value);
		fflush(stdout);
	}
	printf("\n");
	
	// close connection, then the server socket once done
	close(connectionSocket);
	close(serverSocket);
	
	// wait for child to finish then finish
	waitpid(pid, NULL, 0);
	return 0;
}
