#include <stdio.h>

#define MAX 1000

int seen[MAX];

int main() {
    int nums[] = {1, 2, 2, 3, 3, 3, 4, 7, 10, 10, 10};
    int size = sizeof(nums) / sizeof(nums[0]);

    for (int i = 0; i < MAX; i++) {
        seen[i] = 0;
    }

    for (int i = 0; i < size; i++) {
       int key = nums[i];
       seen[key]++;
    } 

    for (int i = 0; i < MAX; i++) {
        if (seen[i] > 1) {
            printf("%d(%d)", i, seen[i]);
        }
    }
    return 0;
}
