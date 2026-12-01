#include<stdio.h>

int main(){
	int at[20],bt[20],ct[20],tat[20],wt[20],done[20] = {0}, rt[20];
	
	int n,i,time = 0, avgWt = 0, avgTat = 0;
	
	printf("Enter no of processes : ");
	scanf("%d",&n);
	
	for(i = 0; i < n; i++){
		printf("Enter AT & BT for P%d : ",i);
		scanf("%d%d",&at[i],&bt[i]);
		rt[i] = bt[i];
	}
	
	int completed = 0;
	while(completed < n){
		int min = 9999;
		int pos = -1;
		
		for(i = 0 ; i < n; i++){
			if(at[i] <= time && rt[i] > 0){
				if(rt[i] < min){
					min = rt[i];
					pos = i;
				}
			}
		}
		
		if(pos == -1){
			time ++;
			continue;
		}
		
		rt[pos] --;
		time ++;
		
		if(rt[pos] == 0){
			ct[pos] = time;
			tat[pos] = ct[pos] - at[pos];
			wt[pos] = tat[pos] - bt[pos];
			
			completed ++;
		}
		
	}
	
	printf("\nProcess\tAT\tBT\tCT\tTAT\tWT ");
	for(i = 0; i < n; i++){
		printf("\n%d\t%d\t%d\t%d\t%d\t%d",i,at[i],bt[i],ct[i],tat[i],wt[i]);
		
		avgWt += wt[i];
		avgTat += tat[i];
	}
	
	printf("\nAverage Waiting Time : %d",avgWt/n);
	printf("\nAverage TurnAround Time : %d",avgTat/n);
	
	return 0;
}


/*
================================================================================
1. THEORY: Preemptive SJF / Shortest Remaining Time First (SRTF)
================================================================================
- SRTF is the preemptive version of Shortest Job First (SJF).
- At every unit of time, the scheduler selects the arrived process with the
  smallest Remaining Time (`rt[i]`).
- If a new process arrives with a burst time smaller than the remaining time of
  the currently running process, the current process is preempted.
- Advantages:
  * Achieves the minimum possible Average Waiting Time among all scheduling
    algorithms (even lower than non-preemptive SJF).
- Disadvantages:
  * High context-switching overhead.
  * Starvation of long processes.
  * Requires knowing remaining burst times in advance.

================================================================================
2. PSEUDO-CODE
================================================================================
1. Input n, and for each process i: AT[i], BT[i], RT[i] = BT[i].
2. Initialize time = 0, completed = 0.
3. While completed < n:
     min = INF, pos = -1
     For i = 0 to n - 1:
         If AT[i] <= time AND RT[i] > 0 AND RT[i] < min:
             min = RT[i]
             pos = i
     If pos == -1:
         time = time + 1
         continue
     RT[pos] = RT[pos] - 1
     time = time + 1
     If RT[pos] == 0:
         CT[pos] = time
         TAT[pos] = CT[pos] - AT[pos]
         WT[pos] = TAT[pos] - BT[pos]
         completed = completed + 1
4. Compute and print Average WT and Average TAT.

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. What is another name for Preemptive SJF?
    -> Shortest Remaining Time First (SRTF).
Q2. When does preemption occur in SRTF?
    -> Whenever a newly arrived process has a burst time strictly less than the
       remaining time of the currently executing process.
Q3. Does SRTF guarantee no starvation?
    -> No, long processes can still starve if shorter processes keep arriving.

================================================================================
4. SOLVED NUMERICAL SUM
================================================================================
Problem:
  P0: AT = 0, BT = 8
  P1: AT = 1, BT = 4
  P2: AT = 2, BT = 9
  P3: AT = 3, BT = 5

Execution Trace:
- t = 0..1: P0 runs (RT: 8->7). At t=1, P1 arrives (BT=4 < 7) -> Preempt P0!
- t = 1..5: P1 runs to completion (RT: 4->0). CT[P1] = 5.
- t = 5: Remaining: P0 (RT=7), P2 (RT=9), P3 (RT=5). Shortest is P3 (5).
- t = 5..10: P3 runs to completion. CT[P3] = 10.
- t = 10..17: P0 runs to completion. CT[P0] = 17.
- t = 17..26: P2 runs to completion. CT[P2] = 26.

Gantt Chart:
| P0 |  P1  |  P3  |   P0   |    P2    |
0    1      5      10       17         26

Calculation Table:
Process | AT | BT | CT | TAT (CT-AT) | WT (TAT-BT)
--------|----|----|----|-------------|------------
P0      | 0  | 8  | 17 | 17 - 0 = 17 | 17 - 8 = 9
P1      | 1  | 4  | 5  | 5 - 1 = 4   | 4 - 4 = 0
P2      | 2  | 9  | 26 | 26 - 2 = 24 | 24 - 9 = 15
P3      | 3  | 5  | 10 | 10 - 3 = 7  | 7 - 5 = 2

Average TAT = (17 + 4 + 24 + 7) / 4 = 52 / 4 = 13.00
Average WT  = (9 + 0 + 15 + 2) / 4  = 26 / 4 = 6.50
================================================================================
*/
