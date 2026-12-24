/*
# 168. Excel Sheet Column Title

- **Difficulty:** Easy
- **Topic:** Math, String
- **Language:** C++ (C++20)
- **LeetCode Link:** [Excel Sheet Column Title](https://leetcode.com/problems/excel-sheet-column-title/)

## Problem Statement
Given an integer `columnNumber`, return *its corresponding column title as it appears in an Excel sheet*.

For example:
- `1 -> A`
- `2 -> B`
- `3 -> C`
- `...`
- `26 -> Z`
- `27 -> AA`
- `28 -> AB`
- `...`

## Intuition & Approach
1. **1-Indexed to 0-Indexed Base-26 Shift:** Excel column titles use a 1-indexed bijective base-26 system (`1..26` map to `'A'..'Z'`), so standard `% 26` fails on multiples of `26` (such as `26 -> Z`). Decrementing `n` by `1` at the start of each iteration shifts the current digit into the `0..25` range (`curr = n % 26`) and aligns the carry/quotient (`n = n / 26`).
2. **Least-to-Most Significant Construction:** Appending `static_cast<char>(curr + 'A')` produces the characters in reverse order, so a final `ranges::reverse(ans)` (or `std::reverse`) yields the valid column title.

## Complexity Analysis
- **Time Complexity:** $O(\log_{26} N)$ — Each iteration divides `n` by `26`, plus a linear reversal of the resulting string of length $O(\log_{26} N)$.
- **Space Complexity:** $O(1)$ auxiliary space (excluding the returned string of length $O(\log_{26} N)$).
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string convertToTitle(int columnNumber) {
        string ans;
        while (columnNumber > 0) {
            columnNumber--;
            int curr = columnNumber % 26;
            columnNumber /= 26;
            ans.push_back(static_cast<char>(curr + 'A'));
        }
        ranges::reverse(ans);
        return ans;
    }
};

int main() {
    Solution sol;
    cout << sol.convertToTitle(1) << endl;
    cout << sol.convertToTitle(28) << endl;
    cout << sol.convertToTitle(701) << endl;
    return 0;
}
