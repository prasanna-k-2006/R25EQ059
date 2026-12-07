#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* longestCommonPrefix(char** strs, int strsSize) {
    if (strsSize == 0) {
        char* empty = (char*)malloc(1);
        empty[0] = '\0';
        return empty;
    }

    int len = (int)strlen(strs[0]);
    char* prefix = (char*)malloc((size_t)(len + 1));
    strcpy(prefix, strs[0]);

    for (int i = 1; i < strsSize; i++) {
        int j = 0;
        while (prefix[j] != '\0' && strs[i][j] != '\0' && prefix[j] == strs[i][j]) {
            j++;
        }
        prefix[j] = '\0';
    }

    return prefix;
}

int main(void) {
    char* s1[] = {"flower", "flow", "flight"};
    char* r1 = longestCommonPrefix(s1, 3);
    printf("Test 1: \"%s\"\n", r1);
    free(r1);

    char* s2[] = {"dog", "racecar", "car"};
    char* r2 = longestCommonPrefix(s2, 3);
    printf("Test 2: \"%s\"\n", r2);
    free(r2);

    char* s3[] = {"", "abc"};
    char* r3 = longestCommonPrefix(s3, 2);
    printf("Test 3: \"%s\"\n", r3);
    free(r3);

    return 0;
}
