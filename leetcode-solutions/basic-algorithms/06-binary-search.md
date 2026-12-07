## Problem: Binary Search (Easy)
**Link:** https://leetcode.com/problems/binary-search/
### Approach
Because the array is sorted, we maintain `left` and `right` search boundaries and check the middle index `mid`. If `nums[mid]` is smaller than `target` we discard the left half (`left = mid + 1`), and if it is larger we discard the right half (`right = mid - 1`).
### Complexity
- Time: O(log n)
- Space: O(1)
### Notes
Using `left + (right - left) / 2` avoids signed integer overflow that could happen with `(left + right) / 2` on large indices. Using `while (left <= right)` properly checks single-element intervals.
