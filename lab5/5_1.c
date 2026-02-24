#include <stdio.h>
#include <stdlib.h>

struct process {
    int id;
    int arrivalTime;
    int burstTime;
    int completionTime;
    int waitingTime;
    int turnaroundTime;
    struct process* next;
};

struct process* createProcess(int id, int burstTime, int arrivalTime) {
    struct process* newProcess = (struct process*)malloc(sizeof(struct process));
    newProcess->id = id;
    newProcess->burstTime = burstTime;
    newProcess->arrivalTime = arrivalTime;
    newProcess->completionTime = 0;
    newProcess->waitingTime = 0;
    newProcess->turnaroundTime = 0;
    newProcess->next = NULL;
    return newProcess;
}

void calculateTimes(struct process* head) {
    int currentTime = 0;
    struct process* temp = head;
    while (temp != NULL) {
        if (currentTime < temp->arrivalTime) {
            currentTime = temp->arrivalTime; 
        }
        temp->completionTime = currentTime + temp->burstTime;
        temp->turnaroundTime = temp->completionTime - temp->arrivalTime; 
        temp->waitingTime = temp->turnaroundTime - temp->burstTime; 
        currentTime = temp->completionTime; 
        temp = temp->next;
    }
}

void displayProcesses(struct process* head) {
    struct process* temp = head;
    int totalWaitingTime = 0, totalTurnaroundTime = 0, count = 0;

    printf("Process ID\tBurst Time\tArrival Time\tCompletion Time\tWaiting Time\tTurnAround Time\n");
    while (temp != NULL) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", temp->id, temp->burstTime, temp->arrivalTime,
        temp->completionTime, temp->waitingTime, temp->turnaroundTime);
        totalWaitingTime += temp->waitingTime;
        totalTurnaroundTime += temp->turnaroundTime;
        count++;
        temp = temp->next;
    }
    printf("Avg. waiting time= %.6f\n", (float)totalWaitingTime / count);
    printf("Avg. turnaround time= %.6f\n", (float)totalTurnaroundTime / count);
}

int main() {
    int n, i, burstTime, arrivalTime;
    struct process *head = NULL, *tail = NULL;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter process ID, burst time, and arrival time for process %d: ", i + 1);
        int id;
        scanf("%d %d %d", &id, &burstTime, &arrivalTime);
        struct process* newProcess = createProcess(id, burstTime, arrivalTime);

        if (head == NULL) {
            head = tail = newProcess;
        } else {
            tail->next = newProcess;
            tail = newProcess;
        }
    }

    calculateTimes(head);
    displayProcesses(head);

    return 0;
}

