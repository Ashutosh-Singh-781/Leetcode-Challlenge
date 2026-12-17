/*
# 118. Pascal's Triangle

- **Difficulty:** Easy
- **Topic:** Array, Dynamic Programming
- **Language:** C++ (C++20)
- **LeetCode Link:** [Pascal's Triangle](https://leetcode.com/problems/pascals-triangle/)

## Problem Statement
Given an integer `numRows`, return the first `numRows` of **Pascal's triangle**.
In **Pascal's triangle**, each number is the sum of the two numbers directly above it as shown:
- Row `0`: `[1]`
- Row `1`: `[1, 1]`
- Row `2`: `[1, 2, 1]`
- Row `3`: `[1, 3, 3, 1]`
- Row `4`: `[1, 4, 6, 4, 1]`

## Intuition & Approach
1. **Row-by-Row DP Construction:** Each `0`-indexed row `i` has length `i + 1`, with `1` at both ends (`currentRow(i + 1, 1)`).
2. **Interior Sum from Previous Row:** For interior indices `1 <= j < i`, each element is the sum of the two adjacent elements directly above it in `prevRow`: `currentRow[j] = prevRow[j - 1] + prevRow[j]`. Append `currentRow` to `result` and update `prevRow` for the next iteration.

## Complexity Analysis
- **Time Complexity:** $O(\text{numRows}^2)$ — The total number of generated entries across all `numRows` rows is $\frac{\text{numRows}(\text{numRows} + 1)}{2}$.
- **Space Complexity:** $O(\text{numRows}^2)$ to store the resulting triangle (and $O(\text{numRows})$ auxiliary space for `prevRow` and `currentRow`).
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> generate(int numRows) {
        vector<vector<int>> result;
        vector<int> prevRow;

        for (int i = 0; i < numRows; i++) {
            vector<int> currentRow(i + 1, 1);

            for (int j = 1; j < i; j++) {
                currentRow[j] = prevRow[j - 1] + prevRow[j];
            }

            result.push_back(currentRow);
            prevRow = currentRow;
        }

        return result;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> triangle = sol.generate(5);
    for (const auto& row : triangle) {
        for (size_t j = 0; j < row.size(); ++j) {
            cout << row[j] << (j + 1 < row.size() ? " " : "");
        }
        cout << "\n";
    }
    return 0;
}
