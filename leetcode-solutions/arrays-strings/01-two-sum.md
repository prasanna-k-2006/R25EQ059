## Problem: Two Sum (Easy)
**Link:** https://leetcode.com/problems/two-sum/
### Approach
We use a single-pass open-addressing hash table in C to map each visited array value to its index. For every element, we compute `target - nums[i]` and check the table before inserting the current element, finding the matching pair in average constant time per lookup.
### Complexity
- Time: O(n)
- Space: O(n)
### Notes
Checking for `target - nums[i]` before inserting `nums[i]` prevents using the same index twice and handles duplicate values such as `[3, 3]` cleanly. Also, casting signed integers to `unsigned int` before modulo avoids negative table indices on negative inputs.
