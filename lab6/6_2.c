#include <stdio.h>
#include <stdlib.h>

struct Process {
    int pid;           // Process ID
    int bt;            // Burst Time
    int at;            // Arrival Time
    int ct;            // Completion Time
    int tat;           // Turnaround Time
    int wt;            // Waiting Time
};

void findWaitingTime(struct Process proc[], int n, int tq) {
    int rem_bt[n];  // remaining burst time
    for (int i = 0; i < n; i++) {
        rem_bt[i] = proc[i].bt;
    }
    
    int t = 0;  // Current time
    int done = 0;  // Track processes completed
    while (done < n) {
        for (int i = 0; i < n; i++) {
            if (rem_bt[i] > 0) {
                if (rem_bt[i] <= tq) {
                    t += rem_bt[i];
                    proc[i].ct = t;
                    proc[i].tat = proc[i].ct - proc[i].at;
                    proc[i].wt = proc[i].tat - proc[i].bt;
                    rem_bt[i] = 0;
                    done++;
                } else {
                    rem_bt[i] -= tq;
                    t += tq;
                }
            }
        }
    }
}

void findTurnaroundTime(struct Process proc[], int n) {
    for (int i = 0; i < n; i++) {
        proc[i].tat = proc[i].ct - proc[i].at;
    }
}

void findAverageTime(struct Process proc[], int n) {
    int total_wt = 0, total_tat = 0;
    printf("\nProcess ID\tArrival Time\tBurst Time\tCompletion Time\tTurnaround Time\tWaiting Time\n");
    for (int i = 0; i < n; i++) {
        total_wt += proc[i].wt;
        total_tat += proc[i].tat;
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", 
               proc[i].pid, proc[i].at, proc[i].bt, proc[i].ct, proc[i].tat, proc[i].wt);
    }
    
    printf("\nAverage Waiting Time: %.2f", (float)total_wt / n);
    printf("\nAverage Turnaround Time: %.2f", (float)total_tat / n);
}

int main() {
    int n, tq;
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    struct Process proc[n];
    
    for (int i = 0; i < n; i++) {
        proc[i].pid = i + 1;
        printf("\nEnter Arrival Time and Burst Time for Process %d: ", proc[i].pid);
        scanf("%d %d", &proc[i].at, &proc[i].bt);
    }
    
    printf("\nEnter Time Quantum: ");
    scanf("%d", &tq);
    
    // Ensure no segmentation fault occurs
    if (n <= 0 || tq <= 0) {
        printf("Invalid input for number of processes or time quantum.\n");
        return 1;  // Exit if invalid input
    }
    
    findWaitingTime(proc, n, tq);
    findAverageTime(proc, n);
    
    return 0;
}

