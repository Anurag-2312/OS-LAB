#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 10  // Define size of array

int arr[SIZE] = {5, 3, 9, 1, 8, 6, 2, 7, 4, 10}; // Unsorted array

// Structure to store start and end index for sorting
typedef struct {
    int left;
    int right;
} ThreadData;

// Merge function to combine two sorted halves
void merge(int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int L[n1], R[n2];

    // Copy data to temp arrays
    for (i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // Merge the temp arrays back
    i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy remaining elements of L[]
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy remaining elements of R[]
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Merge Sort function (Threaded)
void* merge_sort(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    int left = data->left;
    int right = data->right;

    if (left < right) {
        int mid = left + (right - left) / 2;

        // Create thread data for left and right halves
        ThreadData left_data = {left, mid};
        ThreadData right_data = {mid + 1, right};

        pthread_t left_thread, right_thread;

        // Create threads for sorting left and right halves
        pthread_create(&left_thread, NULL, merge_sort, &left_data);
        pthread_create(&right_thread, NULL, merge_sort, &right_data);

        // Wait for both threads to finish
        pthread_join(left_thread, NULL);
        pthread_join(right_thread, NULL);

        // Merge the sorted halves
        merge(left, mid, right);
    }
    return NULL;
}

int main() {
    printf("Original array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Prepare thread data for full array
    ThreadData data = {0, SIZE - 1};
    pthread_t main_thread;

    // Start merge sort using a thread
    pthread_create(&main_thread, NULL, merge_sort, &data);
    pthread_join(main_thread, NULL);

    // Print sorted array
    printf("Sorted array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}

