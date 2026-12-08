// Countdown: the simplest recursion (base case + recursive case)
#include <stdio.h>

void countdown(int n) {
    if(n == 0) {                       // base case: stop here
        printf("Go!\n");
        return;
    }
    printf("%d ", n);
    countdown(n - 1);                  // recursive case: a smaller n each time
}

int main() {
    countdown(3);                      // 3 2 1 Go!
    countdown(5);                      // 5 4 3 2 1 Go!
    countdown(0);                      // base case straight away: Go!

    return 0;
}
