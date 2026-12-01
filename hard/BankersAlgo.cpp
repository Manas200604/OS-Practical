#include <stdio.h>

int main() {
    int n, m;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter number of resource types: ");
    scanf("%d", &m);

    int allocation[n][m], max[n][m], need[n][m];
    int total[m], available[m], work[m];
    int finish[n], safeSequence[n];
    int count = 0, found;

    printf("\nEnter Allocation Matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    printf("\nEnter Max Matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++) {
            scanf("%d", &max[i][j]);
        }
    }

    printf("\nEnter total instances of each resource:\n");
    for (int j = 0; j < m; j++) {
        scanf("%d", &total[j]);
    }

    for (int j = 0; j < m; j++) {
        int allocated = 0;

        for (int i = 0; i < n; i++) {
            allocated += allocation[i][j];
        }

        available[j] = total[j] - allocated;
    }

    for (int i = 0; i < n; i++) {
        finish[i] = 0;

        for (int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    printf("\nNeed Matrix:\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++) {
            printf("%d ", need[i][j]);
        }
        printf("\n");
    }

    printf("\nAvailable Resources: ");
    for (int j = 0; j < m; j++) {
        printf("%d ", available[j]);
        work[j] = available[j];
    }
    printf("\n");

    while (count < n) {
        found = 0;

        for (int i = 0; i < n; i++) {
            if (finish[i] == 0) {
                int j;

                for (j = 0; j < m; j++) {
                    if (need[i][j] > work[j]) {
                        break;
                    }
                }

                if (j == m) {
                    for (int k = 0; k < m; k++) {
                        work[k] += allocation[i][k];
                    }

                    safeSequence[count] = i;
                    count++;
                    finish[i] = 1;
                    found = 1;
                }
            }
        }

        if (found == 0) {
            break;
        }
    }

    if (count == n) {
        printf("\nSystem is in a SAFE state.\n");
        printf("Safe Sequence: ");

        for (int i = 0; i < n; i++) {
            printf("P%d", safeSequence[i]);

            if (i < n - 1) {
                printf(" -> ");
            }
        }

        printf("\n");
    } else {
        printf("\nSystem is in an UNSAFE state.\n");
        printf("No safe sequence exists.\n");
    }

    return 0;
}



/*
================================================================================
1. THEORY: Banker's Algorithm (Deadlock Avoidance)
================================================================================
- Banker's Algorithm is a deadlock avoidance and resource allocation algorithm
  developed by Edsger Dijkstra.
- Before granting a resource request, the OS checks if the system will remain
  in a SAFE state (meaning there exists at least one Safe Sequence of processes
  where every process can complete without deadlock).
- Key Matrices & Vectors (n processes, m resource types):
  * Allocation[n][m]: Resources currently allocated to each process.
  * Max[n][m]: Maximum resources each process may ever request.
  * Need[n][m] = Max[n][m] - Allocation[n][m]: Remaining resources needed.
  * Available[m] = Total[m] - sum(Allocation[*][m]): Currently free resources.
- If a Safe Sequence exists, the system is in a SAFE state (no deadlock).
  Otherwise, it is in an UNSAFE state (deadlock is possible).

================================================================================
2. PSEUDO-CODE (Safety Algorithm)
================================================================================
1. Input n, m, Allocation[n][m], Max[n][m], Total[m].
2. Compute Available[j] = Total[j] - sum_i(Allocation[i][j]).
3. Compute Need[i][j] = Max[i][j] - Allocation[i][j].
4. Initialize Work = Available, Finish[0..n-1] = 0, count = 0.
5. While count < n:
     found = false
     For i = 0 to n - 1:
         If Finish[i] == 0 AND Need[i] <= Work (for all j):
             Work = Work + Allocation[i]
             Finish[i] = 1
             safeSequence[count++] = i
             found = true
     If found == false:
         break
6. If count == n -> SAFE state (print safeSequence).
   Else -> UNSAFE state.

================================================================================
3. POSSIBLE QUESTIONS (VIVA / EXAM)
================================================================================
Q1. What is the difference between Deadlock Prevention and Deadlock Avoidance?
    -> Prevention ensures at least one of the 4 Coffman conditions never holds.
       Avoidance (Banker's) dynamically checks if granting a request keeps the
       system in a safe state.
Q2. Does an UNSAFE state always mean Deadlock?
    -> No. An unsafe state means deadlock *may* occur if processes request
       their maximum remaining resources; a safe state guarantees no deadlock.
Q3. What are the 4 necessary conditions for Deadlock?
    -> Mutual Exclusion, Hold and Wait, No Preemption, Circular Wait.

================================================================================
4. SOLVED NUMERICAL SUM
================================================================================
Problem:
3 Processes (P0, P1, P2), 3 Resource Types (A, B, C).
Total Resources: A = 10, B = 5, C = 7

Allocation:        Max:
   A B C              A B C
P0 0 1 0           P0 7 5 3
P1 2 0 0           P1 3 2 2
P2 3 0 2           P2 9 0 2

Step 1: Calculate Available
Total Allocated = (0+2+3, 1+0+0, 0+0+2) = (5, 1, 2)
Available = Total - Allocated = (10-5, 5-1, 7-2) = (5, 4, 5)
Work = (5, 4, 5)

Step 2: Calculate Need = Max - Allocation
   A B C
P0 7 4 3
P1 1 2 2
P2 6 0 0

Step 3: Find Safe Sequence
- Check P0: Need (7,4,3) <= Work (5,4,5)? No (7 > 5).
- Check P1: Need (1,2,2) <= Work (5,4,5)? Yes!
  -> P1 finishes. Work = (5,4,5) + (2,0,0) = (7, 4, 5).
- Check P2: Need (6,0,0) <= Work (7,4,5)? Yes!
  -> P2 finishes. Work = (7,4,5) + (3,0,2) = (10, 4, 7).
- Check P0: Need (7,4,3) <= Work (10,4,7)? Yes!
  -> P0 finishes. Work = (10,4,7) + (0,1,0) = (10, 5, 7).

Result:
System is in a SAFE state.
Safe Sequence: P1 -> P2 -> P0
================================================================================
*/
