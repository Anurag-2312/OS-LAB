#include <stdio.h>
#include <stdlib.h>

struct process {
    int id;            // Process ID
    int burstTime;     // Burst Time
    int arrivalTime;   // Arrival Time
    int completionTime; // Completion Time
    int waitingTime;   // Waiting Time
    int turnaroundTime; // Turnaround Time
};

void calculateTimes(struct process processes[], int n) {
    int currentTime = 0;
    int completed = 0;
    int minBurstTimeIndex;
    int minBurstTime;

    while (completed < n) {
        minBurstTime = 999999;
        minBurstTimeIndex = -1;

        // Find the process with the minimum burst time that has arrived
        for (int i = 0; i < n; i++) {
            if (processes[i].arrivalTime <= currentTime && processes[i].completionTime == 0) {
                if (processes[i].burstTime < minBurstTime) {
                    minBurstTime = processes[i].burstTime;
                    minBurstTimeIndex = i;
                }
            }
        }

        // If no process is found, increment current time
        if (minBurstTimeIndex == -1) {
            currentTime++;
        } else {
            // Calculate completion time, turnaround time, and waiting time
            processes[minBurstTimeIndex].completionTime = currentTime + processes[minBurstTimeIndex].burstTime;
            processes[minBurstTimeIndex].turnaroundTime = processes[minBurstTimeIndex].completionTime - processes[minBurstTimeIndex].arrivalTime;
            processes[minBurstTimeIndex].waitingTime = processes[minBurstTimeIndex].turnaroundTime - processes[minBurstTimeIndex].burstTime;

            currentTime = processes[minBurstTimeIndex].completionTime;
            completed++;
        }
    }
}

void displayProcesses(struct process processes[], int n) {
    int totalWaitingTime = 0, totalTurnaroundTime = 0;

    printf("Process ID\tBurst Time\tArrival Time\tCompletion Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", 
               processes[i].id, processes[i].burstTime, processes[i].arrivalTime,
               processes[i].completionTime, processes[i].waitingTime, processes[i].turnaroundTime);

        totalWaitingTime += processes[i].waitingTime;
        totalTurnaroundTime += processes[i].turnaroundTime;
    }

    printf("Average waiting time = %.2f\n", (float)totalWaitingTime / n);
    printf("Average turnaround time = %.2f\n", (float)totalTurnaroundTime / n);
}

int main() {
    int n;

    // Input number of processes
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    struct process processes[n];

    // Input process details
    for (int i = 0; i < n; i++) {
        printf("Enter Process ID, Burst Time, and Arrival Time for Process %d: ", i + 1);
        scanf("%d %d %d", &processes[i].id, &processes[i].burstTime, &processes[i].arrivalTime);
        processes[i].completionTime = 0; // Initialize completion time to 0
    }

    // Sort processes by arrival time (optional, but it ensures the right order)
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (processes[i].arrivalTime > processes[j].arrivalTime) {
                struct process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }

    // Calculate times for each process
    calculateTimes(processes, n);

    // Display the process details and averages
    displayProcesses(processes, n);

    return 0;
}

