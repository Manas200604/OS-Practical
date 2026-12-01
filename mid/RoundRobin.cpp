#include<stdio.h>

int main(){
	int at[20],bt[20],ct[20],tat[20],wt[20],rt[20];
	int q[100],front = 0, rear = 0;
	int added[20] = {0},tq;
	
	int n,i,time = 0;
	float avgWt = 0, avgTat = 0;
	
	printf("Enter no of processes : ");
	scanf("%d",&n);
	
	for(i = 0; i < n; i++){
		printf("Enter AT & BT for P%d: ",i);
		scanf("%d %d",&at[i],&bt[i]);
		rt[i] = bt[i];
		
	}
	printf("\nEnter Time Quantum : ");
	scanf("%d",&tq);
	
	int completed = 0;
	
	while(completed < n){
		for(i = 0; i < n ; i++){
			if(at[i] <= time && added[i] == 0){
				q[rear++] = i;
				added[i] = 1;
			}
		}
		
		if(rear == front){
			time ++;
			continue;
		}
		
		int p = q[front++];
		if(rt[p] > tq){
			time += tq;
			rt[p] -= tq;
		}
		else{
			time += rt[p];
			rt[p] = 0;
			completed ++;
			ct[p] = time;
		}
		
		for(i = 0; i < n; i++){
			if(at[i] <= time && added[i] == 0){
				q[rear++] = i;
				added[i] = 1;
			}
		}
		
		if(rt[p] > 0){
			q[rear++] = p;
		}
	}
	
	for(int pos = 0 ; pos < n ; pos++){
		tat[pos] = ct[pos] - at[pos];
		wt[pos] = tat[pos] - bt[pos];
		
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
1. THEORY: Round Robin (RR) CPU Scheduling
================================================================================
- Round Robin is a preemptive CPU scheduling algorithm designed specifically
  for time-sharing systems.
- Each process is assigned a fixed time slice called a Time Quantum (TQ).
- Processes are kept in a Ready Queue (FIFO). The CPU scheduler picks the
  first process from the ready queue, runs it for at most TQ units:
  * If Remaining Time (RT) <= TQ: process finishes and leaves the system.
  * If RT > TQ: process is preempted after TQ units and placed at the back of
    the ready queue.
- Advantages:
  * Fair: every process gets an equal share of the CPU.
  * No starvation; good response time for interactive users.
- Disadvantages:
  * Performance depends heavily on Time Quantum:
    - Too large TQ -> behaves like FCFS.
    - Too small TQ -> too many context switches, high overhead.

================================================================================
2. PSEUDO-CODE
================================================================================
1. Input n, AT[0..n-1], BT[0..n-1], and Time Quantum tq.
2. Set RT[i] = BT[i] for all i; time = 0, completed = 0, Ready Queue q = empty.
3. While completed < n:
     Add all newly arrived processes (AT[i] <= time and not added) to q.
     If q is empty:
         time = time + 1
         continue
     p = pop front of q
     If RT[p] > tq:
         time = time + tq
         RT[p] = RT[p] - tq
     Else:
         time = time + RT[p]
         RT[p] = 0
         completed = completed + 1
         CT[p] = time
     Add all newly arrived processes (AT[i] <= time and not added) to q.
     If RT[p] > 0:
         push p to back of q
4. Compute TAT[i] = CT[i] - AT[i], WT[i] = TAT[i] - BT[i], and averages.

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. What happens if Time Quantum is very large?
    -> Round Robin degenerates into FCFS scheduling.
Q2. What happens if Time Quantum is very small?
    -> Excessive context switching overhead reduces CPU efficiency.
Q3. Is Round Robin preemptive or non-preemptive?
    -> Preemptive.
Q4. Why do we check for newly arrived processes BEFORE pushing the preempted
    process back into the queue?
    -> Standard RR convention: newly arrived processes at time `t` enter the
       ready queue ahead of the process that just finished its quantum at `t`.

================================================================================
4. SOLVED NUMERICAL SUM
================================================================================
Problem (Time Quantum = 2):
  P0: AT = 0, BT = 5
  P1: AT = 1, BT = 4
  P2: AT = 2, BT = 2
  P3: AT = 4, BT = 1

Gantt Chart:
| P0 | P1 | P2 | P0 | P3 | P1 | P0 |
0    2    4    6    8    9    11   12

Calculation Table:
Process | AT | BT | CT | TAT (CT-AT) | WT (TAT-BT)
--------|----|----|----|-------------|------------
P0      | 0  | 5  | 12 | 12 - 0 = 12 | 12 - 5 = 7
P1      | 1  | 4  | 11 | 11 - 1 = 10 | 10 - 4 = 6
P2      | 2  | 2  | 6  | 6 - 2 = 4   | 4 - 2 = 2
P3      | 4  | 1  | 9  | 9 - 4 = 5   | 5 - 1 = 4

Average TAT = (12 + 10 + 4 + 5) / 4 = 31 / 4 = 7.75
Average WT  = (7 + 6 + 2 + 4) / 4   = 19 / 4 = 4.75
================================================================================
*/
