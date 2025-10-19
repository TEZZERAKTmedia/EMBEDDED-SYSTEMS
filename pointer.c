#include <stdio.h>

#define MAX 1000

int seen[MAX];

void intitalize_table(int n*) {
     

}
int main() {
    int nums[] = {1, 2, 2, 3, 3, 3, 4, 7, 10, 10, 10};
    int size = sizeof(nums) / sizeof(nums[0]);

    // Initialize counts
    for (int i = 0; i < MAX; i++) {
        seen[i] = 0;
    }

    // Count occurrences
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

