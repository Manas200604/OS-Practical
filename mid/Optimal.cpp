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
		
		for(int j = 0 ; j < n ;j++){
			if(frames[j] == pages[i]){
				hits++;
				found = 1;
				break;
			}
		}
		
		if(found == 0){
			pos = -1;
			
			for(int j = 0 ; j < frame; j++){
				if(frames[j] == -1){
					pos = j;
					break;
				}
			}
			if(pos == -1){
				int farthest = -1;
				for(int j = 0; j < frame ; j++){
					int k;
					for(k = i + 1; k < n ; k++){
						if(frames[j] == pages[k]){
								break;
						}
					}
					
					if(k == n){
						pos = j;
						break;
					}
					if(k > farthest){
						farthest = k;
						pos = j;
					}
				}
			}
			frames[pos] = pages[i];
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
1. THEORY: Optimal Page Replacement Algorithm (OPT / Belady's Algorithm)
================================================================================
- Optimal page replacement replaces the page that will NOT be used for the
  longest period of time in the FUTURE.
- It gives the lowest possible page fault rate for any fixed number of frames.
- Advantages:
  * Lowest possible page faults (serves as a benchmark for other algorithms).
  * Does NOT suffer from Belady's Anomaly.
- Disadvantages:
  * Impossible to implement in a general-purpose OS because it requires
    knowledge of future page references.

================================================================================
2. PSEUDO-CODE
================================================================================
1. Input n, pages[0..n-1], and number of frames f.
2. Initialize frames[0..f-1] = -1, hits = 0, faults = 0.
3. For i = 0 to n - 1:
     If pages[i] is in frames:
         hits = hits + 1
     Else:
         If there is an empty frame (-1):
             put pages[i] in empty frame
         Else:
             For each frame j:
                 Find next index k > i where pages[k] == frames[j]
                 If not found (k == n), choose frame j immediately
             Choose frame j with maximum k (farthest in future)
             frames[pos] = pages[i]
         faults = faults + 1
4. Print total hits and total faults.

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. Why is Optimal Page Replacement not used in real operating systems?
    -> Because it requires future knowledge of the page reference string.
Q2. What is the purpose of studying Optimal Page Replacement?
    -> It serves as a theoretical benchmark to evaluate how close practical
       algorithms (like LRU) come to the best possible performance.
Q3. Does Optimal suffer from Belady's Anomaly?
    -> No.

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
2    | 2       | 0       | 1       | Fault (7 is farthest in future)
0    | 2       | 0       | 1       | HIT
3    | 2       | 0       | 3       | Fault (1 is never used again)
0    | 2       | 0       | 3       | HIT
4    | 2       | 4       | 3       | Fault (0 used at idx 10, 2 at 8, 3 at 9? Wait: 0 is at idx 10)
       -> At idx 7 (page 4): 2 is at 8, 3 is at 9, 0 is at 10 -> 0 is farthest!
2    | 2       | 4       | 3       | HIT
3    | 2       | 4       | 3       | HIT
0    | 2       | 0       | 3       | Fault (4 is never used again)
3    | 2       | 0       | 3       | HIT
2    | 2       | 0       | 3       | HIT

Total Page Faults = 7
Total Page Hits   = 6
================================================================================
*/
