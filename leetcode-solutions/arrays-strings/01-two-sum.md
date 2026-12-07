## Problem: Two Sum (Easy)
**Link:** https://leetcode.com/problems/two-sum/
### Approach
We check each pair of elements using two nested loops where `j` always starts at `i + 1`. When `nums[i] + nums[j] == target`, we store `i` and `j` in a dynamically allocated array of size 2 and return it immediately.
### Complexity
- Time: O(n^2)
- Space: O(1)
### Notes
Starting `j` at `i + 1` ensures we never use the same element twice and handles duplicate values like `[3, 3]`. For very large arrays, a hash table or sorting with two pointers can improve time complexity.
