#include<stdio.h>

int main(){
	int pages[50],frames[10],time[10];
	int n,frame;
	int hits = 0;
	int faults = 0,pos = 0,counter = 0;
	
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
		time[i] = 0;
	}
	
	int found;
	
	for(int i = 0; i < n ; i++){
		found = 0;
		counter ++;
		
		for(int j = 0 ; j < frame ; j++){
			if(pages[i] == frames[j]){
				hits++;
				time[j] = counter;
				found = 1;
				break;
			}
		}
		
		if(found == 0){
			pos = -1;
			for(int j = 0 ; j < frame ; j++){
				if(frames[j] == -1){
					pos = j;
					break;
				}
			}
			
			if(pos == -1){
				int min = time[0];
				pos = 0;
				
				for(int j = 1 ; j < frame ; j++){
					if(time[j] < min){
						min = time[j];
						pos = j;
					}
				}
				
				
			}
			frames[pos] = pages[i];
				time[pos] = counter;
				
				faults++;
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
1. THEORY: LRU (Least Recently Used) Page Replacement Algorithm
================================================================================
- LRU replaces the page in memory that has not been used for the longest
  period of time (i.e., looking backward in time).
- It is based on the principle of Locality of Reference (recently used pages
  are likely to be used again soon).
- Implementation:
  * A `counter` is incremented on every page reference.
  * Each frame stores the `time[j]` (counter value) when it was last accessed
    (both on a HIT and on a FAULT).
  * When replacement is needed, the frame with the minimum `time[j]` is chosen.
- Advantages:
  * Does NOT suffer from Belady's Anomaly (it is a stack algorithm).
  * Good approximation of Optimal page replacement.
- Disadvantages:
  * Higher overhead than FIFO (requires tracking timestamps/counters or a stack).

================================================================================
2. PSEUDO-CODE
================================================================================
1. Input n, pages[0..n-1], and number of frames f.
2. Initialize frames[0..f-1] = -1, time[0..f-1] = 0, counter = 0, hits = 0, faults = 0.
3. For i = 0 to n - 1:
     counter = counter + 1
     found = false
     For j = 0 to f - 1:
         If frames[j] == pages[i]:
             hits = hits + 1
             time[j] = counter
             found = true
             break
     If found == false:
         pos = index of first empty frame (-1), or -1 if none
         If pos == -1:
             pos = index j with minimum time[j]
         frames[pos] = pages[i]
         time[pos] = counter
         faults = faults + 1
4. Print total hits and total faults.

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. Does LRU suffer from Belady's Anomaly?
    -> No, LRU is a stack-based algorithm and never suffers from Belady's Anomaly.
Q2. How does LRU differ from FIFO?
    -> FIFO replaces the oldest loaded page, whereas LRU replaces the page
       that was least recently accessed (even if loaded earlier, a HIT
       updates its recency).
Q3. What hardware support is typically used for LRU?
    -> Counters (logical clock) or a hardware stack.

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
2    | 2       | 0       | 1       | Fault (LRU is 7)
0    | 2       | 0       | 1       | HIT
3    | 2       | 0       | 3       | Fault (LRU is 1)
0    | 2       | 0       | 3       | HIT
4    | 4       | 0       | 3       | Fault (LRU is 2)
2    | 4       | 0       | 2       | Fault (LRU is 3)
3    | 3       | 0       | 2       | Fault (LRU is 4)
0    | 3       | 0       | 2       | HIT
3    | 3       | 0       | 2       | HIT
2    | 3       | 0       | 2       | HIT

Total Page Faults = 8
Total Page Hits   = 5
================================================================================
*/
