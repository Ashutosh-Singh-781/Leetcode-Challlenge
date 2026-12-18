/*
# 119. Pascal's Triangle II

- **Difficulty:** Easy
- **Topic:** Array, Dynamic Programming
- **Language:** C++ (C++20)
- **LeetCode Link:** [Pascal's Triangle II](https://leetcode.com/problems/pascals-triangle-ii/)

## Problem Statement
Given an integer `rowIndex`, return the `rowIndex`-th (**0-indexed**) row of **Pascal's triangle**.
In **Pascal's triangle**, each number is the sum of the two numbers directly above it.

## Intuition & Approach
1. **Multiplicative Binomial Formula:** Row `rowIndex` consists of the binomial coefficients $\binom{r}{0}, \binom{r}{1}, \dots, \binom{r}{r}$ where $r = \text{rowIndex}$. Using the recurrence:
   $$\binom{r}{k} = \binom{r}{k - 1} \cdot \frac{r - k + 1}{k}$$
   we can generate each subsequent entry directly from `prev` in $O(1)$ arithmetic per step without storing earlier rows.
2. **Overflow-Safe Accumulation:** Initialize `res` with `{1}` and `prev = 1`. For `k` from `1` to `rowIndex`, compute `next_val = prev * (rowIndex - k + 1) / k` in `long long` (multiplying before dividing because the product is guaranteed divisible by `k`), append `static_cast<int>(next_val)`, and advance `prev`.

## Complexity Analysis
- **Time Complexity:** $O(\text{rowIndex})$ — A single pass computes all `rowIndex + 1` entries.
- **Space Complexity:** $O(\text{rowIndex})$ for the output vector `res` ($O(1)$ auxiliary space).
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> getRow(int rowIndex) {
        vector<int> res(1, 1);
        long long prev = 1;
        for (int k = 1; k <= rowIndex; k++) {
            long long next_val = prev * (rowIndex - k + 1) / k;
            res.push_back(static_cast<int>(next_val));
            prev = next_val;
        }
        return res;
    }
};

int main() {
    Solution sol;
    vector<int> row = sol.getRow(3);
    for (size_t i = 0; i < row.size(); ++i) {
        cout << row[i] << (i + 1 < row.size() ? " " : "");
    }
    cout << "\n";
    return 0;
}
