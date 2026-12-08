// Sum of an array using recursion: sum of n elements = last element + sum of the first n-1
#include <stdio.h>

int arraySum(int arr[], int n) {
    if(n == 0)                         // base case: an empty array adds up to 0
        return 0;
    return arr[n - 1] + arraySum(arr, n - 1);
}

int main() {
    int arr[] = {3, 7, 2, 8, 5};
    int n = 5;

    printf("Sum = %d\n", arraySum(arr, n));        // 25
    printf("Sum of first 3 = %d\n", arraySum(arr, 3)); // 3 + 7 + 2 = 12
    printf("Sum of none = %d\n", arraySum(arr, 0));    // base case: 0

    return 0;
}
