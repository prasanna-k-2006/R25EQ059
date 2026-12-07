## Problem: Move Zeroes (Easy)
**Link:** https://leetcode.com/problems/move-zeroes/
### Approach
We keep a write pointer `pos` starting at `0` for the next non-zero element. As `i` scans through the array, whenever `nums[i]` is non-zero we swap it with `nums[pos]` and advance `pos`, pushing all zeroes to the end in one pass.
### Complexity
- Time: O(n)
- Space: O(1)
### Notes
Swapping preserves the original relative order of all non-zero elements and handles single-element inputs like `[0]` without extra checks or temporary arrays.
