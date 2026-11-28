// Find the second largest DISTINCT element in an array (one pass)

#include <stdio.h>

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    if (n < 2) {
        printf("Need at least 2 elements\n");
        return 0;
    }

    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    int largest = arr[0];
    int second = 0;
    int hasSecond = 0;      // flag: do we have a second largest yet?

    for (int i = 1; i < n; i++) {
        if (arr[i] > largest) {
            second = largest;
            hasSecond = 1;
            largest = arr[i];
        } else if (arr[i] < largest && (!hasSecond || arr[i] > second)) {
            second = arr[i];
            hasSecond = 1;
        }
    }

    if (hasSecond)
        printf("Second largest = %d\n", second);
    else
        printf("No second largest (all elements are equal)\n");

    return 0;
}