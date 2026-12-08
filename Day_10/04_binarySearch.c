// Recursive binary search (Practical 16): returns the index of key, or -1
#include <stdio.h>

int binarySearch(int arr[], int low, int high, int key) {
    if(low > high)                     // base case: nothing left to search
        return -1;

    int mid = (low + high) / 2;
    if(arr[mid] == key)                // base case: found
        return mid;

    if(key < arr[mid])
        return binarySearch(arr, low, mid - 1, key);   // search the left half
    return binarySearch(arr, mid + 1, high, key);      // search the right half
}

void search(int arr[], int n, int key) {
    int pos = binarySearch(arr, 0, n - 1, key);
    if(pos == -1)
        printf("%d not found\n", key);
    else
        printf("%d found at index %d\n", key, pos);
}

int main() {
    int arr[] = {2, 5, 8, 12, 16, 23, 38, 56, 72, 91};   // must be sorted
    int n = 10;

    search(arr, n, 23);                // index 5
    search(arr, n, 2);                 // first element: index 0
    search(arr, n, 91);                // last element: index 9
    search(arr, n, 40);                // not in the array

    return 0;
}
