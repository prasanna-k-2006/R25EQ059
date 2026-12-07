## Problem: Reverse String (Easy)
**Link:** https://leetcode.com/problems/reverse-string/
### Approach
We use two pointers starting at opposite ends of the character array (`left = 0` and `right = sSize - 1`). In each iteration while `left < right`, we swap the two characters using a temporary variable and move both pointers inward until they meet in the middle.
### Complexity
- Time: O(n)
- Space: O(1)
### Notes
When `sSize` is `0` or `1`, `left < right` is immediately false, so the loop does not execute and no out-of-bounds memory access occurs.
