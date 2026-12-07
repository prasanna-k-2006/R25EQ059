## Problem: Longest Common Prefix (Easy)
**Link:** https://leetcode.com/problems/longest-common-prefix/
### Approach
We start by copying the first string as our initial `prefix`. Then we compare `prefix` character by character with each remaining string and place a null terminator `'\0'` at the first mismatch to shrink `prefix` in place.
### Complexity
- Time: O(S) where S is the total number of characters across all strings
- Space: O(m) where m is the length of the first string for the returned copy
### Notes
Checking `prefix[j] != '\0' && strs[i][j] != '\0'` prevents reading past the end of shorter or empty strings like `""`. Returning a dynamically allocated copy ensures LeetCode's C test harness can safely free the result.
