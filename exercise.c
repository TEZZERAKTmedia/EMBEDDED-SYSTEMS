#include <stdio.h>


int main () {
    int lower, upper, step;
    int far, cel;
    lower = 0;
    upper = 1000;
    step = 20;
    far = lower;
    while (far <= upper) {
        cel = 5 * (far-32)/9;
        printf("%d\t%d\n", far, cel);
        far += step;
    }
}
