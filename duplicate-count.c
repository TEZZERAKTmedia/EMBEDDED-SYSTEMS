#include <stdio.h>

#define MAX 1000

int seen[MAX];  // count array

int main() {
    int nums[] = {3, 7, 1, 7, 5, 7, 3};
    int size = sizeof(nums) / sizeof(nums[0]);

    // Initialize counts
    for (int i = 0; i < MAX; i++) {
        seen[i] = 0;
    }

    // Count each number
    for (int i = 0; i < size; i++) {
        int key = nums[i];
        seen[key]++;
    }

    // Print only duplicates
    for (int i = 0; i < MAX; i++) {
        if (seen[i] > 1) {
            printf("%d(%d)\n", i, seen[i]);
        }
    }

    return 0;
}

