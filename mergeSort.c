#include<stdio.h>

void merge(int arr[], int start, int mid, int end) {
    int p1 = start, p2 = mid + 1, k = 0;
    int c[end - start + 1];
    while(p1 <= mid && p2 <= end) {
        if(arr[p1] < arr[p2]) {
            c[k++] = arr[p1++];
        }
        else {
            c[k++] = arr[p2++];
        }
    }

    while(p1 <= mid) {
        c[k++] = arr[p1++];
    }
    while(p2 <= end) {
        c[k++] = arr[p2++];
    }
    
    for(int i = 0; i < k; i++) {
        arr[start] = c[i];
        start++;
    }
}

void mergeSort(int arr[], int start, int end) {
    if(start == end) {
        return;
    }
    int mid = (start + end)/2;
    mergeSort(arr, start, mid);
    mergeSort(arr, mid+1, end);
    merge(arr, start, mid, end);
}

int main() {
    int arr[] = {10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    mergeSort(arr, 0, 9);
    for(int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
}