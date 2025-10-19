#include <stdio.h>
#include <string.h>

void reverse_range(char *out, int left, int right) {
    while (left < right) {
        char phrase = out[left];
        out[left] = out[right];
        out[right] = phrase;
        left++;
        right--;
    }

}

void reverse_word(char *out) {
    int len = strlen(out);
    reverse_range(out, 0, len-1);
    int start = 0;

    for(int i = 0; i <= len; i++) {
        if(out[i] == ' ' || out[i] == '\0') {
            reverse_range(out, start, i - 1);
            start = i + 1;
        }
    }
}

int main() {
    char phrase[] = "Hello rivian world";
    reverse_word(phrase);
    printf("%s\n", phrase);

}
