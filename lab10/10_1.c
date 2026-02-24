#include <stdio.h>
#include <pthread.h>

#define SIZE 10

int arr[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
int sum1 = 0, sum2 = 0; // To store partial sums

// Function to sum first half of the array
void* sum_first_half(void* arg) {
    for (int i = 0; i < SIZE / 2; i++) {
        sum1 += arr[i];
    }
    pthread_exit(NULL);
}

// Function to sum second half of the array
void* sum_second_half(void* arg) {
    for (int i = SIZE / 2; i < SIZE; i++) {
        sum2 += arr[i];
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t thread1, thread2;

    // Create two threads
    pthread_create(&thread1, NULL, sum_first_half, NULL);
    pthread_create(&thread2, NULL, sum_second_half, NULL);

    // Wait for threads to finish
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    // Compute total sum
    int total_sum = sum1 + sum2;

    // Display the results
    printf("Elements of the array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Output of 1st Thread:\nSum of elements from the beginning of the array: %d\n", sum1);
    printf("Output of 2nd Thread:\nSum of elements from the end of the array: %d\n", sum2);
    printf("Output of Main Process:\nSum of all elements in the array: %d\n", total_sum);

    return 0;
}

