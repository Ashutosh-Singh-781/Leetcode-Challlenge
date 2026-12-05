/*
# 69. Sqrt(x)

- **Difficulty:** Easy
- **Topic:** Math, Binary Search
- **Language:** C++
- **LeetCode Link:** [Sqrt(x)](https://leetcode.com/problems/sqrtx/)

## Problem Statement
Given a non-negative integer `x`, return *the square root of `x` rounded down to the nearest integer*. The returned integer should be non-negative as well.
You must **not** use any built-in exponent function or operator (such as `pow(x, 0.5)` in C++ or `x ** 0.5` in Python).

## Intuition & Approach
1. **Binary Search on Answer Space:** Since $\lfloor \sqrt{x} \rfloor$ is monotonic with respect to its square, we binary search over candidate roots in `[1, x]` (handling `x == 0` and `x == 1` immediately).
2. **Overflow-Safe Squaring:** Compute `mid = start + (end - start) / 2` and cast `mid` to `long long` when computing `square = static_cast<long long>(mid) * mid` so squaring large 32-bit integers does not overflow.
3. **Search Boundary Updates:**
   - If `square == x`, return `mid`.
   - If `square > x`, search lower values (`end = mid - 1`).
   - If `square < x`, search higher values (`start = mid + 1`).
   When the loop terminates, `end` holds the largest integer whose square is at most `x`.

## Complexity Analysis
- **Time Complexity:** $O(\log X)$ — The search interval halves on each iteration.
- **Space Complexity:** $O(1)$ auxiliary space.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int mySqrt(int x) {
        if (x == 0 || x == 1)
            return x;

        int start = 1;
        int end = x;
        int mid = -1;

        while (start <= end) {
            mid = start + (end - start) / 2;
            long long square = static_cast<long long>(mid) * mid;

            if (square > x)
                end = mid - 1;
            else if (square == x)
                return mid;
            else
                start = mid + 1;
        }

        return end;
    }
};

int main() {
    Solution sol;
    cout << sol.mySqrt(4) << endl;
    cout << sol.mySqrt(8) << endl;
    return 0;
}