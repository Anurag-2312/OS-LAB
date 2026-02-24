#include <stdio.h>
#include <limits.h>

typedef struct
{
    int pid, arrival, burst, remaining, completion, turnaround, waiting;
} Process;

void sjfPreemptive(Process processes[], int n)
{
    int completed = 0, time = 0, minIndex;
    int shortestRemaining = INT_MAX;

    while (completed < n)
    {
        minIndex = -1;
        shortestRemaining = INT_MAX;

        // Find process with the shortest remaining time at current time
        for (int i = 0; i < n; i++)
        {
            if (processes[i].arrival <= time && processes[i].remaining > 0)
            {
                if (processes[i].remaining < shortestRemaining)
                {
                    shortestRemaining = processes[i].remaining;
                    minIndex = i;
                }
            }
        }

        if (minIndex == -1)
        {
            // No process is available at this time, move time forward
            time++;
            continue;
        }

        // Execute the selected process for 1 time unit
        processes[minIndex].remaining--;
        time++;

        // If process is completed
        if (processes[minIndex].remaining == 0)
        {
            completed++;
            processes[minIndex].completion = time;
            processes[minIndex].turnaround = processes[minIndex].completion - processes[minIndex].arrival;
            processes[minIndex].waiting = processes[minIndex].turnaround - processes[minIndex].burst;
        }
    }
}

// Function to display results
void display(Process processes[], int n)
{
    float avgWT = 0, avgTAT = 0;

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
    {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n", processes[i].pid, processes[i].arrival,
               processes[i].burst, processes[i].completion, processes[i].turnaround,
               processes[i].waiting);
        avgWT += processes[i].waiting;
        avgTAT += processes[i].turnaround;
    }
    printf("\nAverage Waiting Time: %.2f", avgWT / n);
    printf("\nAverage Turnaround Time: %.2f\n", avgTAT / n);
}

// Main function
int main()
{
    int n;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    Process processes[n];

    for (int i = 0; i < n; i++)
    {
        printf("Enter Process ID, Arrival Time, and Burst Time: ");
        scanf("%d %d %d", &processes[i].pid, &processes[i].arrival, &processes[i].burst);
        processes[i].remaining = processes[i].burst;
    }

    sjfPreemptive(processes, n);
    display(processes, n);

    return 0;
}
