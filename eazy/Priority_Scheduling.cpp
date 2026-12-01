#include<stdio.h>

int main(){
	int at[20],bt[20],ct[20],tat[20],wt[20],done[20] = {0}, pt[20];
	
	int n,i,time = 0;
	float avgWt = 0, avgTat = 0;
	
	printf("Enter no of processes : ");
	scanf("%d",&n);
	
	for(i = 0; i < n; i++){
		printf("Enter AT , BT & Priority for P%d : ",i);
		scanf("%d %d %d",&at[i],&bt[i],&pt[i]);
		
	}
	
	int completed = 0;
	while(completed < n){
		int min = 9999;
		int pos = -1;
		
		for(i = 0; i < n; i++){
			if(at[i] <= time && done[i] == 0){
				if(pt[i] < min){
					min = pt[i];
					pos = i;
				}
			}
		}
		
		if(pos == -1){
			time ++;
			continue;
		}
		
		time += bt[pos];
		done[pos] = 1;
		ct[pos] = time;
		tat[pos] = ct[pos] - at[pos];
		wt[pos] = tat[pos] - bt[pos];
		
		completed ++;
	}
	
	printf("\nProcess\tAT\tBT\tCT\tTAT\tWT ");
	for(i = 0; i < n; i++){
		printf("\n%d\t%d\t%d\t%d\t%d\t%d",i,at[i],bt[i],ct[i],tat[i],wt[i]);
		
		avgWt += wt[i];
		avgTat += tat[i];
	}
	
	printf("\nAverage Waiting Time : %.2f",avgWt/n);
	printf("\nAverage TurnAround Time : %.2f",avgTat/n);
	
	return 0;
}


/*
================================================================================
1. THEORY: Non-Preemptive Priority CPU Scheduling
================================================================================
- Each process is assigned a priority number.
- In this implementation, a LOWER number indicates HIGHER priority (`pt[i] < min`).
- Among all processes that have arrived (`at[i] <= time`) and are not yet
  completed (`done[i] == 0`), the CPU is allocated to the one with the highest
  priority.
- Since it is non-preemptive, once a process starts executing, it runs to
  completion.
- Advantages:
  * Important/urgent processes are executed first.
- Disadvantages:
  * Starvation (Indefinite Blocking): Low-priority processes may wait
    indefinitely if high-priority processes keep arriving.
  * Solution to Starvation: Aging (gradually increasing the priority of waiting
    processes over time).

================================================================================
2. PSEUDO-CODE
================================================================================
1. Input n, and for each process i: AT[i], BT[i], Priority[i].
2. Initialize time = 0, completed = 0, done[0..n-1] = 0.
3. While completed < n:
     min = INF, pos = -1
     For i = 0 to n - 1:
         If AT[i] <= time AND done[i] == 0 AND Priority[i] < min:
             min = Priority[i]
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
Q1. What is Starvation in Priority Scheduling, and how is it solved?
    -> Low-priority processes never get CPU time if high-priority processes
       keep arriving. Solved by Aging.
Q2. In your code, does a higher or lower number mean higher priority?
    -> Lower number = higher priority (because we check `pt[i] < min`).
Q3. What is the difference between Preemptive and Non-Preemptive Priority Scheduling?
    -> In preemptive, a newly arrived higher-priority process interrupts the
       currently running process. In non-preemptive, it waits until the
       current process finishes.

================================================================================
4. SOLVED NUMERICAL SUM
================================================================================
Problem (Lower number = Higher priority):
  P0: AT = 0, BT = 4, Priority = 2
  P1: AT = 1, BT = 3, Priority = 1
  P2: AT = 2, BT = 1, Priority = 4
  P3: AT = 3, BT = 5, Priority = 3

Execution Trace:
- At t = 0: Only P0 has arrived -> P0 runs (0 to 4).
- At t = 4: P1, P2, P3 have arrived. Highest priority is P1 (1) -> P1 runs (4 to 7).
- At t = 7: P2 (4), P3 (3) remain. Highest priority is P3 (3) -> P3 runs (7 to 12).
- At t = 12: P2 (4) runs (12 to 13).

Gantt Chart:
|  P0  |  P1  |   P3   | P2 |
0      4      7        12   13

Calculation Table:
Process | AT | BT | Pri | CT | TAT (CT-AT) | WT (TAT-BT)
--------|----|----|-----|----|-------------|------------
P0      | 0  | 4  | 2   | 4  | 4 - 0 = 4   | 4 - 4 = 0
P1      | 1  | 3  | 1   | 7  | 7 - 1 = 6   | 6 - 3 = 3
P2      | 2  | 1  | 4   | 13 | 13 - 2 = 11 | 11 - 1 = 10
P3      | 3  | 5  | 3   | 12 | 12 - 3 = 9  | 9 - 5 = 4

Average TAT = (4 + 6 + 11 + 9) / 4 = 30 / 4 = 7.50
Average WT  = (0 + 3 + 10 + 4) / 4 = 17 / 4 = 4.25
================================================================================
*/
