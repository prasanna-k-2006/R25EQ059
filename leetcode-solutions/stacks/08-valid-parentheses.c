#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool isValid(char* s) {
    int len = (int)strlen(s);
    char* stack = (char*)malloc((size_t)(len + 1));
    int top = -1;

    for (int i = 0; i < len; i++) {
        char c = s[i];
        if (c == '(' || c == '{' || c == '[') {
            stack[++top] = c;
        } else {
            if (top == -1) {
                free(stack);
                return false;
            }
            char open = stack[top--];
            if ((c == ')' && open != '(') ||
                (c == '}' && open != '{') ||
                (c == ']' && open != '[')) {
                free(stack);
                return false;
            }
        }
    }

    bool valid = (top == -1);
    free(stack);
    return valid;
}

int main(void) {
    printf("Test 1: %s\n", isValid("()[]{}") ? "true" : "false");
    printf("Test 2: %s\n", isValid("(]") ? "true" : "false");
    printf("Test 3: %s\n", isValid("([{}])") ? "true" : "false");

    return 0;
}
