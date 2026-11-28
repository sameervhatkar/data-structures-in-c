// Insert an element at a position, then delete an element at a position
#include <stdio.h>

void display(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[100], n, pos, value;

    printf("Enter number of elements (max 99): ");
    scanf("%d", &n);
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);

    // ---- insert ----
    printf("Enter position (0 to %d) and value to insert: ", n);
    scanf("%d %d", &pos, &value);
    if (pos < 0 || pos > n) {
        printf("Invalid position\n");
    } else {
        for (int i = n - 1; i >= pos; i--)    // shift right, starting from the end
            arr[i + 1] = arr[i];
        arr[pos] = value;
        n++;
        printf("After insert: ");
        display(arr, n);
    }

    // ---- delete ----
    printf("Enter position (0 to %d) to delete: ", n - 1);
    scanf("%d", &pos);
    if (pos < 0 || pos >= n) {
        printf("Invalid position\n");
    } else {
        for (int i = pos; i < n - 1; i++)     // shift left, starting after pos
            arr[i] = arr[i + 1];
        n--;
        printf("After delete: ");
        display(arr, n);
    }

    return 0;
}