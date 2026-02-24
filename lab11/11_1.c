#include <stdio.h>
#include <stdbool.h>

#define P 5  // Number of processes
#define R 3  // Number of resource types

// Function to check if a process can safely execute
bool isSafe(int available[], int max[P][R], int allocation[P][R]) {
    int need[P][R]; // Need matrix
    bool finish[P] = {false}; // Track finished processes
    int work[R]; // Work array (copy of available resources)

    // Calculate Need Matrix: Need = Max - Allocation
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            need[i][j] = max[i][j] - allocation[i][j];

    // Copy Available to Work
    for (int i = 0; i < R; i++)
        work[i] = available[i];

    int safeSeq[P]; // Safe sequence
    int count = 0;

    while (count < P) {
        bool found = false;

        for (int i = 0; i < P; i++) {
            if (!finish[i]) { // If process is not finished
                int j;
                for (j = 0; j < R; j++)
                    if (need[i][j] > work[j])
                        break;

                if (j == R) { // If all needed resources are available
                    for (int k = 0; k < R; k++)
                        work[k] += allocation[i][k]; // Release resources

                    safeSeq[count++] = i; // Add to safe sequence
                    finish[i] = true;
                    found = true;
                }
            }
        }

        if (!found) { // No safe sequence found
            printf("System is in an unsafe state!\n");
            return false;
        }
    }

    // Print Safe Sequence
    printf("System is in a safe state. Safe sequence: ");
    for (int i = 0; i < P; i++)
        printf("P%d ", safeSeq[i]);
    printf("\n");

    return true;
}

int main() {
    int allocation[P][R] = {
        {0, 1, 0}, // P0
        {2, 0, 0}, // P1
        {3, 0, 2}, // P2
        {2, 1, 1}, // P3
        {0, 0, 2}  // P4
    };

    int max[P][R] = {
        {7, 5, 3}, // P0
        {3, 2, 2}, // P1
        {9, 0, 2}, // P2
        {2, 2, 2}, // P3
        {4, 3, 3}  // P4
    };

    int available[R] = {3, 3, 2}; // Available resources

    isSafe(available, max, allocation);
    return 0;
}

