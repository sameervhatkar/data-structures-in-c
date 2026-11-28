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


int isPali(char str[]) {
    int len = length(str);
    int i = 0, j = len-1;
    while(i < j) {
        if(str[i] != str[j])
            return 0;
        i++;
        j--;
    }
    return 1;
}

int main() {
    char b[50];

    fgets(b, sizeof(b), stdin);
    if(isPali(b)) {
        printf("It is palindrome\n");
    }
    else {
        printf("It is not palindrome\n");
    }

}