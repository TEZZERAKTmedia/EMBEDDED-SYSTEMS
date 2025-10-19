#include <stdio.h>
#include <stdbool.h>

#define MAX 1000

bool seen[MAX];

int main() {
    int nums[] = {3, 7, 1, 7, 5};
    int size = sizeof(nums) / sizeof(nums[0]);;
    
    for (int i = 0; i < MAX; i++) {
        seen[i] = false;
    }
    
    for (int i = 0; i < size; i++) {
        int key = nums[i];
        seen[key]++;
    }

    for (int i = 0; i < MAX; i++ ) {
        if (seen[i] > 0) {
            printf("%d appears %d times \n", i, seen[i]);
        }
    }

    for (int i = 0; i < size; i++) {
        int key = nums[i];
        if (seen[key]) {
            printf("Duplicate found: %d\n", key);

        } else {
            seen[key] = true;
        }


    }
}
