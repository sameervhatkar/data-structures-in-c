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

void convertIntoUpperCase(char str[]) {
    int len = length(str);
    for(int i = 0; i < len; i++) {
        if(str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - 32;
        }
    }
}

int main() {
    char b[50];

    fgets(b, sizeof(b), stdin);
    convertIntoUpperCase(b);

    printf("%s", b);

}