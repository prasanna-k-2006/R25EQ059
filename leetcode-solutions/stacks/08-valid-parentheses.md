## Problem: Valid Parentheses (Easy)
**Link:** https://leetcode.com/problems/valid-parentheses/
### Approach
We use a character array as a LIFO stack (`top = -1`). Opening brackets are pushed onto the stack, and whenever a closing bracket appears we pop the top bracket and verify it is the matching opening type.
### Complexity
- Time: O(n)
- Space: O(n)
### Notes
Checking `top == -1` before popping prevents invalid reads when a string begins with a closing bracket like `"]"`, and checking `top == -1` at the end catches unclosed opening brackets like `"("`.
