#include <stdio.h>
#include <stdlib.h>
#include <time.h>
/*
 * Lucas Wang
 * Intro to Operating System
 * lab1
 */


int main(void) {
	int randomNumber;
	printf("Hello world! This is Introduction to Operating Systems, CS 6233, Fall 2026!\n");
	printf("Lucas Wang ");
	
	srand(time(NULL));
	randomNumber = rand() % 100;
	
	printf("%d",randomNumber);
	
	printf("\n");
	return 0;
}
