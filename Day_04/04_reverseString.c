#include<stdio.h>

int length(char str[]) {
    int len = 0;
    int i = 0;
    while(str[i] != '\0' && str[i] != '\n') {
        len++;
        i++;
    }
    return len;
}

void reverse(char str[]) {
    int n = length(str);
    int i = 0, j = n-1;
    while(i < j) {
        char t = str[i];
        str[i] = str[j];
        str[j] = t;
        i++;
        j--;
    }
}

int main() {
    char str[50];

    fgets(str, sizeof(str), stdin);

    reverse(str);
    printf("%s", str);
}