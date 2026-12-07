#include <stdio.h>
#include <stdlib.h>

struct ListNode {
    int val;
    struct ListNode *next;
};

struct ListNode* reverseList(struct ListNode* head) {
    struct ListNode* prev = NULL;
    struct ListNode* curr = head;

    while (curr != NULL) {
        struct ListNode* next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }

    return prev;
}

struct ListNode* newNode(int val) {
    struct ListNode* node = (struct ListNode*)malloc(sizeof(struct ListNode));
    node->val = val;
    node->next = NULL;
    return node;
}

void printAndFree(const char* label, struct ListNode* head) {
    printf("%s [", label);
    while (head != NULL) {
        struct ListNode* next = head->next;
        printf("%d%s", head->val, next ? ", " : "");
        free(head);
        head = next;
    }
    printf("]\n");
}

int main(void) {
    struct ListNode* head1 = newNode(1);
    head1->next = newNode(2);
    head1->next->next = newNode(3);
    head1->next->next->next = newNode(4);
    head1->next->next->next->next = newNode(5);
    printAndFree("Test 1:", reverseList(head1));

    struct ListNode* head2 = NULL;
    printAndFree("Test 2:", reverseList(head2));

    return 0;
}
