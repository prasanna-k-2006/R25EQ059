## Problem: Valid Anagram (Easy)
**Link:** https://leetcode.com/problems/valid-anagram/
### Approach
First we compare the lengths of both strings; if they differ, they cannot be anagrams. Then we use a 26-element integer array to add 1 for each character in `s` and subtract 1 for each character in `t`, returning `true` only if every count ends at 0.
### Complexity
- Time: O(n)
- Space: O(1)
### Notes
Checking `strlen(s) != strlen(t)` up front avoids out-of-bounds reads on `t` when `s` is longer, and handles unequal-length edge cases like `"a"` and `"ab"` in constant time.
