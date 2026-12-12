/*
# 171. Excel Sheet Column Number

- **Difficulty:** Easy
- **Topic:** Math, String
- **Language:** C++
- **LeetCode Link:** [Excel Sheet Column Number](https://leetcode.com/problems/excel-sheet-column-number/)

## Problem Statement
Given a string `columnTitle` that represents the column title as appears in an Excel sheet, return *its corresponding column number*.

For example:
- `A -> 1`
- `B -> 2`
- `C -> 3`
- `...`
- `Z -> 26`
- `AA -> 27`
- `AB -> 28`
- `...`

## Intuition & Approach
1. **1-Indexed Base-26 Positional Evaluation:** Excel column titles behave like a base-26 positional number system with digit values `1` through `26` (`'A'` maps to `1`, `'B'` to `2`, ..., `'Z'` to `26`) rather than `0` through `25`.
2. **Horner's Rule Left-to-Right:** For each character `ch` in `columnTitle`, shift the accumulated total by multiplying by `26` and add `ch - 'A' + 1`. Using `long long` for `ans` prevents signed 32-bit overflow during intermediate multiplications before casting to `int`.

## Complexity Analysis
- **Time Complexity:** $O(N)$ where $N$ is the length of `columnTitle`.
- **Space Complexity:** $O(1)$ auxiliary space.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int titleToNumber(string columnTitle) {
        long long ans = 0;

        // Positional system in base-26 with digits A..Z mapped to 1..26.
        for (char ch : columnTitle) {
            ans = ans * 26 + (ch - 'A' + 1);
        }

        return (int)ans;
    }
};

int main() {
    Solution sol;
    cout << sol.titleToNumber("A") << endl;
    cout << sol.titleToNumber("AB") << endl;
    cout << sol.titleToNumber("ZY") << endl;
    return 0;
}