// Hash functions for string keys: adding the characters vs multiplying by 31
#include <stdio.h>

#define SIZE 7

// adds the character codes: words with the same letters always get the same index
int sumHash(char s[]) {
    int sum = 0;
    for(int i = 0; s[i] != '\0'; i++) {
        sum = sum + s[i];
    }
    return sum % SIZE;
}

// multiplies by 31 before adding each character: the order of the letters matters
// (% SIZE inside the loop keeps h small, so it never overflows)
int hashString(char s[]) {
    int h = 0;
    for(int i = 0; s[i] != '\0'; i++) {
        h = (h * 31 + s[i]) % SIZE;
    }
    return h;
}

int main() {
    char words[4][10] = {"cat", "act", "tab", "bat"};

    printf("Word  sumHash  hashString\n");
    for(int i = 0; i < 4; i++) {
        printf("%-5s %-8d %d\n", words[i], sumHash(words[i]), hashString(words[i]));
    }
    /*
    Word  sumHash  hashString
    cat   4        3
    act   4        5
    tab   3        5
    bat   3        1
    */

    // sumHash: cat and act collide (same letters), and so do tab and bat
    // hashString: cat and act are now different; tab and act still collide,
    // because collisions can only be reduced, never avoided
    return 0;
}
