// Merge sort: split the array into two halves, sort each half,
// then merge the two sorted halves into one sorted part.
#include <stdio.h>

// merges the sorted parts arr[low..mid] and arr[mid+1..high]
void merge(int arr[], int low, int mid, int high) {
    int temp[high - low + 1];
    int i = low, j = mid + 1, k = 0;
    while(i <= mid && j <= high) {
        if(arr[i] <= arr[j]) {         // <= takes the left one on a tie: stable
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while(i <= mid) {                  // copy what is left of the left part
        temp[k++] = arr[i++];
    }
    while(j <= high) {                 // copy what is left of the right part
        temp[k++] = arr[j++];
    }
    for(k = 0; k < high - low + 1; k++) {
        arr[low + k] = temp[k];        // copy the merged values back
    }
}

void mergeSort(int arr[], int low, int high) {
    if(low < high) {                   // 0 or 1 element: already sorted
        int mid = (low + high) / 2;
        mergeSort(arr, low, mid);      // sort the left half
        mergeSort(arr, mid + 1, high); // sort the right half
        merge(arr, low, mid, high);    // merge the two sorted halves
    }
}

void printArray(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = 7;

    printf("Before: ");
    printArray(arr, n);                // 38 27 43 3 9 82 10

    mergeSort(arr, 0, n - 1);

    printf("Sorted: ");
    printArray(arr, n);                // 3 9 10 27 38 43 82

    return 0;
}
