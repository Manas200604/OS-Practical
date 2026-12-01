#include<stdio.h>

int main(){
	int at[20],bt[20],ct[20],tat[20],wt[20],done[20] = {0};
	
	int n,i,time = 0, avgWt = 0, avgTat = 0;
	
	printf("Enter no of processes : ");
	scanf("%d",&n);
	
	for(i = 0; i < n; i++){
		printf("Enter AT & BT for P%d : ",i);
		scanf("%d%d",&at[i],&bt[i]);
	}
	
	int completed = 0;
	
	while(completed < n){
		int min = 9999;
		int pos = -1;
		
		for(i = 0; i < n; i++){
			if(done[i] == 0 && at[i] <= time){
				if(bt[i] < min){
					min = bt[i];
					pos = i;
				}
			}
		}
		
		if(pos == -1){
			time ++;
			continue;
		}
		
		time += bt[pos];
		
		ct[pos] = time;
		tat[pos] = ct[pos] - at[pos];
		wt[pos] = tat[pos] - bt[pos];
		done[pos] = 1;
		completed ++;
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
1. THEORY: Shortest Job First (SJF) - Non-Preemptive CPU Scheduling
================================================================================
- SJF selects the waiting process with the smallest Burst Time (BT) to execute
  next.
- Since this is Non-Preemptive SJF, once a process starts running, it continues
  until it finishes its entire burst time.
- Advantages:
  * Provably optimal in minimizing Average Waiting Time for a given set of
    processes.
- Disadvantages:
  * Starvation: Long processes may never execute if short processes keep arriving.
  * Burst Time cannot be known in advance in real operating systems (must be
    predicted using exponential averaging).

================================================================================
2. PSEUDO-CODE
================================================================================
1. Input n, and for each process i: AT[i], BT[i].
2. Initialize time = 0, completed = 0, done[0..n-1] = 0.
3. While completed < n:
     min = INF, pos = -1
     For i = 0 to n - 1:
         If done[i] == 0 AND AT[i] <= time AND BT[i] < min:
             min = BT[i]
             pos = i
     If pos == -1:
         time = time + 1   // CPU idle
         continue
     time = time + BT[pos]
     CT[pos] = time
     TAT[pos] = CT[pos] - AT[pos]
     WT[pos] = TAT[pos] - BT[pos]
     done[pos] = 1
     completed = completed + 1
4. Compute and print Average WT and Average TAT.

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. Why is SJF considered optimal?
    -> It gives the minimum possible average waiting time among all
       non-preemptive scheduling algorithms.
Q2. What is the main practical difficulty in implementing SJF?
    -> Knowing the exact future CPU burst time of a process beforehand.
Q3. What is the preemptive version of SJF called?
    -> Shortest Remaining Time First (SRTF).
Q4. Can SJF cause starvation?
    -> Yes, processes with long burst times can starve if short jobs keep arriving.

================================================================================
4. SOLVED NUMERICAL SUM
================================================================================
Problem:
  P0: AT = 0, BT = 7
  P1: AT = 2, BT = 4
  P2: AT = 4, BT = 1
  P3: AT = 5, BT = 4

Execution Trace:
- At t = 0: Only P0 has arrived -> P0 runs (0 to 7).
- At t = 7: P1 (BT=4), P2 (BT=1), P3 (BT=4) have arrived.
  Shortest BT is P2 (1) -> P2 runs (7 to 8).
- At t = 8: P1 (BT=4) and P3 (BT=4) tie; P1 picked first -> P1 runs (8 to 12).
- At t = 12: P3 runs (12 to 16).

Gantt Chart:
|   P0   | P2 |  P1  |  P3  |
0        7    8      12     16

Calculation Table:
Process | AT | BT | CT | TAT (CT-AT) | WT (TAT-BT)
--------|----|----|----|-------------|------------
P0      | 0  | 7  | 7  | 7 - 0 = 7   | 7 - 7 = 0
P1      | 2  | 4  | 12 | 12 - 2 = 10 | 10 - 4 = 6
P2      | 4  | 1  | 8  | 8 - 4 = 4   | 4 - 1 = 3
P3      | 5  | 4  | 16 | 16 - 5 = 11 | 11 - 4 = 7

Average TAT = (7 + 10 + 4 + 11) / 4 = 32 / 4 = 8.00
Average WT  = (0 + 6 + 3 + 7) / 4   = 16 / 4 = 4.00
================================================================================
*/
