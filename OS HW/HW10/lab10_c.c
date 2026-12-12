#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int frame_number;
    int present_bit;
    int reference_bit;
} PageTableEntry;

void PageTraceGenerator(int page_trace[], int n, int p) {
	// simulate a random page trace gen
    for (int i = 0; i < n; i++) {
        page_trace[i] = rand() % p;
    }
}

int FindVictim(PageTableEntry page_table[], const int page_in_frame[],
               int f, int *clock_hand) {
	// Follow the algo we did in class, go through each of them, reference bit as second chance,
	// and go until we choose one to evict
    while(true){
        int candidate = page_in_frame[*clock_hand];
        *clock_hand = (*clock_hand + 1) % f;

        if (page_table[candidate].reference_bit == 0) {
            return candidate;
        }

        page_table[candidate].reference_bit = 0;
    }
}


int Simulate(const int page_trace[], int n, int p, int f) {
    PageTableEntry page_table[p];
    int num_page_faults = 0;
    int num_frames_avail = f;
    
    int clock_hand = 0;
	int page_in_frame[f];
    
    
    // Go through them once to initalize the page table
    for (int page = 0; page < p; page++) {
        page_table[page].frame_number = -1;
        page_table[page].present_bit = 0;
        page_table[page].reference_bit = 0;
    }

	// Go through n traces
    for (int i = 0; i < n; i++) {
		int page = page_trace[i];

		// if it is present
		if (page_table[page].present_bit == 1) {
			page_table[page].reference_bit = 1;
			continue;
		}

		num_page_faults++;
		int frame;
		// if there is space, decrement, if not , evict with find victim
		if (num_frames_avail > 0) {
			frame = f - num_frames_avail;
			num_frames_avail--;
		} else {
			int victim = FindVictim(page_table, page_in_frame, f, &clock_hand);
			frame = page_table[victim].frame_number;

			page_table[victim].frame_number = -1;
			page_table[victim].present_bit = 0;
			page_table[victim].reference_bit = 0;
		}

		page_in_frame[frame] = page;
		page_table[page].frame_number = frame;
		page_table[page].present_bit = 1;
		page_table[page].reference_bit = 1;
	}

    return num_page_faults;
}

int main(int argc, char *argv[]) {
	// Check if input arg is correct
	if(argc != 3){
		printf("Incorrect amount of argument inputed\n");
		return 1;
	}
	
	// take input into n and d
	int n = atoi(argv[1]);
    int p = atoi(argv[2]);
    
    // requirement in the question	
	if (n < 16 || p < 8) {
        printf("Require: n < 16 and p < 8\n");
        return 1;
    }

    printf("Trace length n: %d\n", n);
    printf("Page numbers p: %d\n", p);
    
    // create a store for page trace with size n
    int page_trace[n];
    PageTraceGenerator(page_trace, n, p);
    
    printf("The number of faults vs The number of frames allocated\n");
	for (int f = 4; f <= p; f++) {
		int faults = Simulate(page_trace, n, p, f);
		printf("%d,%d\n", f, faults);
	}
	
	return 0;
}
