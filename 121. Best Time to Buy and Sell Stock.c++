/*
# 121. Best Time to Buy and Sell Stock

- **Difficulty:** Easy
- **Topic:** Array, Dynamic Programming
- **Language:** C++ (C++20)
- **LeetCode Link:** [Best Time to Buy and Sell Stock](https://leetcode.com/problems/best-time-to-buy-and-sell-stock/)

## Problem Statement
You are given an array `prices` where `prices[i]` is the price of a given stock on the $i$-th day.
You want to maximize your profit by choosing a **single day** to buy one stock and choosing a **different day in the future** to sell that stock.
Return *the maximum profit you can achieve from this transaction*. If you cannot achieve any profit, return `0`.

## Intuition & Approach
1. **Running Minimum Cost (One-Pass DP):** To sell on day `i`, the best possible buy price is the minimum price seen on any earlier day `0 .. i - 1`. Track that lowest entry price in `buy` (initialized to `prices[0]`) and the best profit so far in `profit`.
2. **Update or Sell:** For each subsequent day `i`:
   - If `prices[i] < buy`, update `buy = prices[i]` (a lower buying opportunity cannot yield a higher profit today than an earlier low).
   - Otherwise, check if selling today (`prices[i] - buy`) beats `profit`, and update `profit` if so.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Single scan through `prices` of length $N$.
- **Space Complexity:** $O(1)$ auxiliary space.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int buy = prices[0];
        int profit = 0;
        for (int i = 1; i < static_cast<int>(ssize(prices)); i++) {
            if (prices[i] < buy) {
                buy = prices[i];
            } else if (prices[i] - buy > profit) {
                profit = prices[i] - buy;
            }
        }
        return profit;
    }
};

int main() {
    Solution sol;
    vector<int> prices1 = {7, 1, 5, 3, 6, 4};
    vector<int> prices2 = {7, 6, 4, 3, 1};
    cout << sol.maxProfit(prices1) << endl;
    cout << sol.maxProfit(prices2) << endl;
    return 0;
}
