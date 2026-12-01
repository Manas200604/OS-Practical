#include<stdio.h>

int main(){
	int pages[50],frames[10];
	int n,frame;
	int hits = 0;
	int faults = 0,pos = 0;
	
	printf("\nEnter no of pages : ");
	scanf("%d",&n);
	
	printf("\n Enter Reference String : ");
	for(int i = 0; i < n ; i++){
		scanf("%d",&pages[i]);
	}
	
	printf("Enter no of Frames : ");
	scanf("%d",&frame);
	
	for(int i = 0; i < frame ; i++){
		frames[i] = -1;
	}
	
	int found;
	
	for(int i = 0; i < n ; i++){
		found = 0;
		
		for(int j = 0 ; j < frame; j++){
			if(pages[i] == frames[j]){
				hits ++;
				found = 1;
				break;
			}
		} 
		
		if(found == 0){
			frames[pos] = pages[i];
			pos = (pos+1) % frame;
			faults ++;
		}
		
		printf("\nPage %d  ",pages[i]);
		for(int j = 0; j < frame; j++){
			if(frames[j] == -1){
				printf(" - ");
			}
			else{
				printf(" %d ",frames[j]);
			}
		}
		
		if(found == 1){
			printf("HIT");
		}
		else{
			printf("Fault");
		}
		
		printf("\n");
	}
	
	printf("\n\nTotal Page Hits : %d",hits);
	printf("\nTotal Page Faults : %d",faults);
	return 0;
}


/*
================================================================================
1. THEORY: FIFO (First-In, First-Out) Page Replacement Algorithm
================================================================================
- FIFO is the simplest page replacement algorithm used in virtual memory
  management.
- When a page fault occurs and all frames are full, the OS replaces the
  oldest page in memory (the one that was loaded first).
- Advantages:
  * Very easy to implement using a circular queue / pointer (`pos = (pos + 1) % frame`).
  * Low overhead.
- Disadvantages:
  * Poor performance compared to Optimal or LRU.
  * Suffers from Belady's Anomaly: increasing the number of page frames can
    paradoxically increase the number of page faults for certain reference strings.
- Key Terms:
  * Page Hit: Requested page is already present in a frame.
  * Page Fault: Requested page is not in any frame (must be loaded from disk).

================================================================================
2. PSEUDO-CODE
================================================================================
1. Input number of pages n, reference string pages[0..n-1], and number of frames f.
2. Initialize frames[0..f-1] = -1, hits = 0, faults = 0, pos = 0.
3. For each page p in pages:
     found = false
     For j = 0 to f - 1:
         If frames[j] == p:
             hits = hits + 1
             found = true
             break
     If found == false:
         frames[pos] = p
         pos = (pos + 1) % f
         faults = faults + 1
4. Print total hits and total faults.

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. What is Belady's Anomaly? Does FIFO suffer from it?
    -> Belady's Anomaly is the phenomenon where increasing the number of frames
       causes more page faults. Yes, FIFO suffers from it (e.g., reference string
       1, 2, 3, 4, 1, 2, 5, 1, 2, 3, 4, 5 with 3 frames vs 4 frames).
Q2. What is the difference between a Page Hit and a Page Fault?
    -> Hit: page is in RAM (frames). Fault: page is not in RAM, causing a load.
Q3. How is Hit Ratio / Fault Ratio calculated?
    -> Hit Ratio = Hits / Total Pages; Fault Ratio = Faults / Total Pages.

================================================================================
4. SOLVED NUMERICAL SUM
================================================================================
Problem:
Reference String: 7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2
Number of Frames = 3

Step-by-step Trace:
Page | Frame 0 | Frame 1 | Frame 2 | Status
-----|---------|---------|---------|-------
7    | 7       | -       | -       | Fault
0    | 7       | 0       | -       | Fault
1    | 7       | 0       | 1       | Fault
2    | 2       | 0       | 1       | Fault (replaces 7)
0    | 2       | 0       | 1       | HIT
3    | 2       | 3       | 1       | Fault (replaces 0)
0    | 2       | 3       | 0       | Fault (replaces 1)
4    | 4       | 3       | 0       | Fault (replaces 2)
2    | 4       | 2       | 0       | Fault (replaces 3)
3    | 4       | 2       | 3       | Fault (replaces 0)
0    | 0       | 2       | 3       | Fault (replaces 4)
3    | 0       | 2       | 3       | HIT
2    | 0       | 2       | 3       | HIT

Total Page Faults = 10
Total Page Hits   = 3
================================================================================
*/
