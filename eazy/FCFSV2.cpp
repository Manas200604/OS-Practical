#include<stdio.h>

int main(){
	int at[20],bt[20],ct[20],tat[20],wt[20],pid[20];
	int i, n, temp;
	float  avgwt = 0, avgtat = 0;
	
	printf("\nEnter the no of processes : ");
	scanf("%d",&n);
	
	for(i = 0; i < n; i++){
		printf("\nEnter AT and BT of P%d: ",i);
		scanf("%d %d",&at[i],&bt[i]);
		pid[i] = i;
	}
	
	for(i = 0; i < n; i++){
		for(int j = 0; j < n-i-1 ; j++){
			
			if(at[j] > at[j + 1]){
				temp = at[j];
				at[j] = at[j+1];
				at[j+1] = temp;
				
				temp = bt[j];
				bt[j] = bt[j+1];
				bt[j+1] = temp;
				
				temp = pid[j];
				pid[j] = pid[j+1];
				pid[j+1] = temp;
			}	
		}
		
	}
	ct[0] = at[0] + bt[0];
	
	for(i = 1; i < n; i++){
		if(ct[i - 1] < at [i])
			ct[i] = at[i] + bt[i];
		else
			ct[i] = ct[i - 1] + bt[i]; 
	}
	
	for(i = 0; i < n; i++){
		tat[i] = ct[i] - at[i];
		wt[i] = tat[i] - bt[i];
		
		avgtat += tat[i];
		avgwt += wt[i];
	}
	
	printf("\nProcess\tAT\tBT\tCT\t\TAT\tWT");
	for(i = 0; i < n ; i++){
		printf("\nP%d\t%d\t%d\t%d\t%d\t%d",
			pid[i],at[i],bt[i],ct[i],tat[i],wt[i]);
	}
	
	printf("\nAverage Waiting Time : %.2f",(avgwt/n));
	printf("\nAverage TurnAround Time : %.2f",(avgtat/n));
	
	return 0;
}


/*
================================================================================
1. THEORY: First Come First Serve (FCFS) CPU Scheduling
================================================================================
- FCFS is the simplest non-preemptive CPU scheduling algorithm.
- Processes are executed in the exact order of their Arrival Time (AT).
- Once a process gets the CPU, it runs until it finishes its Burst Time (BT)
  or blocks for I/O.
- Advantages:
  * Simple to understand and easy to implement (uses a FIFO queue).
  * No starvation (every process eventually gets the CPU).
- Disadvantages:
  * Convoy Effect: A long CPU-bound process can hold the CPU, causing many
    short processes to wait, increasing Average Waiting Time.
  * Not suitable for time-sharing / interactive systems.
- Formulas:
  * Completion Time (CT) = Time at which process finishes execution.
  * Turnaround Time (TAT) = CT - AT
  * Waiting Time (WT) = TAT - BT

================================================================================
2. PSEUDO-CODE
================================================================================
1. Input number of processes n, and for each process i: AT[i], BT[i], PID[i] = i.
2. Sort all processes in ascending order of Arrival Time (AT).
3. Set CT[0] = AT[0] + BT[0].
4. For i = 1 to n - 1:
     If CT[i-1] < AT[i]:
         CT[i] = AT[i] + BT[i]   // CPU was idle
     Else:
         CT[i] = CT[i-1] + BT[i]
5. For i = 0 to n - 1:
     TAT[i] = CT[i] - AT[i]
     WT[i] = TAT[i] - BT[i]
6. Calculate Avg TAT = sum(TAT) / n, Avg WT = sum(WT) / n.
7. Display table and averages.

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. Is FCFS preemptive or non-preemptive?
    -> Non-preemptive.
Q2. What is the Convoy Effect in FCFS?
    -> When a process with a large burst time arrives first, all smaller
       processes behind it have to wait, leading to high average waiting time.
Q3. Can starvation occur in FCFS?
    -> No, every process gets executed in order of arrival.
Q4. What data structure is used to implement FCFS?
    -> FIFO Queue.
Q5. What happens if the CPU is idle when the next process arrives?
    -> Completion Time = Arrival Time + Burst Time (handled by `if (ct[i-1] < at[i])`).

================================================================================
4. SOLVED NUMERICAL SUM
================================================================================
Problem:
Consider 4 processes with the following Arrival Time (AT) and Burst Time (BT):
  P0: AT = 0, BT = 5
  P1: AT = 1, BT = 3
  P2: AT = 2, BT = 8
  P3: AT = 3, BT = 6

Gantt Chart:
|  P0  |  P1  |    P2    |   P3   |
0      5      8          16       22

Calculation Table:
Process | AT | BT | CT | TAT (CT-AT) | WT (TAT-BT)
--------|----|----|----|-------------|------------
P0      | 0  | 5  | 5  | 5 - 0 = 5   | 5 - 5 = 0
P1      | 1  | 3  | 8  | 8 - 1 = 7   | 7 - 3 = 4
P2      | 2  | 8  | 16 | 16 - 2 = 14 | 14 - 8 = 6
P3      | 3  | 6  | 22 | 22 - 3 = 19 | 19 - 6 = 13

Average TAT = (5 + 7 + 14 + 19) / 4 = 45 / 4 = 11.25
Average WT  = (0 + 4 + 6 + 13) / 4  = 23 / 4 = 5.75
================================================================================
*/
