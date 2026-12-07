## Problem: Reverse Linked List (Easy) - Bonus
**Link:** https://leetcode.com/problems/reverse-linked-list/
### Approach
We reverse the singly linked list iteratively using three pointers: `prev`, `curr`, and `next`. In each step, we save `curr->next`, point `curr->next` backward to `prev`, and advance `prev` and `curr` one node forward until `curr` reaches `NULL`.
### Complexity
- Time: O(n)
- Space: O(1)
### Notes
Saving `curr->next` before overwriting `curr->next = prev` is essential so we do not lose access to the rest of the list. An empty list (`head == NULL`) naturally skips the loop and returns `NULL`.
