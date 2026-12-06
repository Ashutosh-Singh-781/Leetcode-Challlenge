/*
# 70. Climbing Stairs

- **Difficulty:** Easy
- **Topic:** Math, Dynamic Programming, Memoization
- **Language:** C++
- **LeetCode Link:** [Climbing Stairs](https://leetcode.com/problems/climbing-stairs/)

## Problem Statement
You are climbing a staircase. It takes `n` steps to reach the top.
Each time you can either climb `1` or `2` steps. In how many distinct ways can you climb to the top?

## Intuition & Approach
1. **Fibonacci Recurrence:** To reach step `n`, your last move was either a `1`-step climb from `n - 1` or a `2`-step climb from `n - 2`. Thus, $\text{ways}(n) = \text{ways}(n - 1) + \text{ways}(n - 2)$, with base cases $\text{ways}(1) = 1$ and $\text{ways}(2) = 2$ (and $\text{ways}(0) = 1$ if reached).
2. **Top-Down Memoization:** Cache computed states in `dp[n]` (initialized to `-1`) so each subproblem from `3` to `n` is solved once, avoiding exponential recursion.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each state `dp[i]` is computed at most once.
- **Space Complexity:** $O(N)$ — For the `dp` memoization table and recursion call stack up to depth `N`.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int solve(int n, vector<int>& dp) {
        if (n <= 2)
            return n;

        if (dp[n] != -1)
            return dp[n];

        dp[n] = solve(n - 1, dp) + solve(n - 2, dp);
        return dp[n];
    }

    int climbStairs(int n) {
        if (n <= 2)
            return n;
        vector<int> dp(n + 1, -1);
        return solve(n, dp);
    }
};

int main() {
    Solution sol;
    cout << sol.climbStairs(2) << endl;
    cout << sol.climbStairs(3) << endl;
    cout << sol.climbStairs(5) << endl;
    return 0;
}