#include <stdio.h>

void reverseString(char* s, int sSize) {
    int left = 0;
    int right = sSize - 1;
    while (left < right) {
        char temp = s[left];
        s[left] = s[right];
        s[right] = temp;
        left++;
        right--;
    }
}

int main(void) {
    char s1[] = {'h', 'e', 'l', 'l', 'o'};
    reverseString(s1, 5);
    printf("Test 1: %.*s\n", 5, s1);

    char s2[] = {'A'};
    reverseString(s2, 1);
    printf("Test 2: %.*s\n", 1, s2);

    return 0;
}
