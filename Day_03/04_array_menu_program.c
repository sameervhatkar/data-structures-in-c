#include <stdio.h>

int search(int arr[], int n, int key) {
    for (int i = 0; i < n; i++)
        if (arr[i] == key)
            return i;
    return -1;
}

int insert(int arr[], int n, int cap, int pos, int value) {
    if (n == cap || pos < 0 || pos > n) {
        printf("Cannot insert\n");
        return n;
    }
    for (int i = n - 1; i >= pos; i--)
        arr[i + 1] = arr[i];
    arr[pos] = value;
    return n + 1;
}

int deleteAt(int arr[], int n, int pos) {
    if (pos < 0 || pos >= n) {
        printf("Invalid position\n");
        return n;
    }
    for (int i = pos; i < n - 1; i++)
        arr[i] = arr[i + 1];
    return n - 1;
}

void display(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main(void) {
    int arr[100], cap = 100, n = 0;
    int choice, pos, value;

    do {
        printf("\n1.Search 2.Insert 3.Delete 4.Display 0.Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Value to search: ");
            scanf("%d", &value);
            pos = search(arr, n, value);
            if (pos == -1)
                printf("Not found\n");
            else
                printf("Found at position %d\n", pos);
            break;
        case 2:
            printf("Position and value: ");
            scanf("%d %d", &pos, &value);
            n = insert(arr, n, cap, pos, value);
            break;
        case 3:
            printf("Position to delete: ");
            scanf("%d", &pos);
            n = deleteAt(arr, n, pos);
            break;
        case 4:
            display(arr, n);
            break;
        case 0:
            printf("Bye\n");
            break;
        default:
            printf("Invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}