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

void printChars(const char* label, const char* s, int size) {
    printf("%s [", label);
    for (int i = 0; i < size; i++) {
        printf("%c%s", s[i], (i + 1 < size) ? ", " : "");
    }
    printf("]\n");
}

int main(void) {
    char s1[] = {'h', 'e', 'l', 'l', 'o'};
    reverseString(s1, 5);
    printChars("Test 1 (Typical):", s1, 5);

    char s2[] = {'A'};
    reverseString(s2, 1);
    printChars("Test 2 (Single char):", s2, 1);

    reverseString(NULL, 0);
    printChars("Test 3 (Empty):", "", 0);

    return 0;
}
