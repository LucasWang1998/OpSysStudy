#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <unistd.h>
#include <fcntl.h>

#define BUFFER_SIZE 128

/*
 * Lucas Wang
 * Intro to Operating System
 * lab 2 
 */
 
 int main(int argc, char *argv[]){
	 // Check for input
	 if(argc != 2){
		 printf("Wrong Format, only put file name after.\n");
		 return 1;
	 }
	 
	 int processID = (int)getppid();
	 printf("Parent Process ID is: %d\n",processID);
	 // flush to make the text appear before sleep
	 fflush(stdout);
	 
	 // create random number between 0-9
	 srand(time(NULL));
	 int randomNumber = rand() % 10;
	 sleep(randomNumber);
	 
	 // Unix open file
	 int fd = open(argv[1], O_RDONLY);
	 if(fd == -1){
		 // apparently use perror instead of printf when error reporintg a unix call
		 perror("File open failed");
		 return 1;
	 }
	  
	 char buff[BUFFER_SIZE];
	 ssize_t byteRead =  read(fd,buff,BUFFER_SIZE-1); // -1 For null terminator
	 while(byteRead > 0){
		 buff[byteRead] = '\0'; // add null terminator to end of buffer 
		 printf("%s",buff);
		 byteRead =  read(fd,buff,BUFFER_SIZE-1); // read again from where the pointer left off
	 } 
	 
	 //check if the loop is ended by success or failure
	 if(byteRead == -1){
		 perror("File read failed");
		 close(fd);
		 return 1;
	 }
	 
	 close(fd);
	 
	 return 0;
}
