## Problem: Best Time to Buy and Sell Stock (Easy)
**Link:** https://leetcode.com/problems/best-time-to-buy-and-sell-stock/
### Approach
We scan through the prices once while tracking the lowest price seen so far (`minPrice`). At each day, we either update `minPrice` if today's price is cheaper or check if selling today beats our `bestProfit`.
### Complexity
- Time: O(n)
- Space: O(1)
### Notes
When prices strictly decrease (or there is only 1 day), `bestProfit` stays `0` because we never sell at a loss. Tracking the running minimum avoids a slow nested loop over every buy/sell pair.
