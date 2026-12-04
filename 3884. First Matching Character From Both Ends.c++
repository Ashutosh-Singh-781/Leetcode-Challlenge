/*
# 3884. First Matching Character From Both Ends

- **Difficulty:** Easy
- **Topic:** String, Two Pointers
- **Language:** C++
- **LeetCode Link:** [LeetCode Problem](https://leetcode.com/problems/)

## Problem Statement
Given a string `s` of length `n`, find the smallest index `i` (`0 <= i < n`) such that `s[i] == s[n - i - 1]`. Return `-1` if no such index exists.

## Intuition & Approach
1. **Symmetric Index Scan:** Compare characters from the front (`i`) and the corresponding mirror position from the back (`n - i - 1`).
2. **Half-String Bound:** Because `n - (n - i - 1) - 1 == i`, checking `i` up to `n / 2` covers every index pair without redundant reverse checks. Return the first index `i` where `s[i] == s[n - i - 1]`, or `-1` if none match.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — At most $\lfloor N / 2 \rfloor + 1$ character comparisons are performed.
- **Space Complexity:** $O(1)$ auxiliary space.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = s.size();
        for (int i = 0; i <= n / 2; ++i)
            if (s[i] == s[n - i - 1])
                return i;
        return -1;
    }
};

int main() {
    Solution sol;
    cout << sol.firstMatchingIndex("abcda") << endl;
    cout << sol.firstMatchingIndex("abcd") << endl;
    return 0;
}