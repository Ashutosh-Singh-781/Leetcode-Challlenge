/*
# 1201. Ugly Number III

- **Difficulty:** Medium
- **Topic:** Math, Binary Search, Number Theory
- **Language:** C++ (C++20)
- **LeetCode Link:** [Ugly Number III](https://leetcode.com/problems/ugly-number-iii/)

## Problem Statement
An **ugly number** is a positive integer that is divisible by `a`, `b`, or `c`.
Given four integers `n`, `a`, `b`, and `c`, return *the `n`-th ugly number*.
The test cases are generated so that the answer will be in the range `[1, 2 * 10^9]`.

## Intuition & Approach
1. **Inclusion-Exclusion Counting:** Any positive integer divisible by at least one of `a`, `b`, or `c` is counted using inclusion-exclusion over multiples up to `x`:
   $$\operatorname{count}(x) = \left\lfloor \frac{x}{a} \right\rfloor + \left\lfloor \frac{x}{b} \right\rfloor + \left\lfloor \frac{x}{c} \right\rfloor - \left\lfloor \frac{x}{\operatorname{lcm}(a, b)} \right\rfloor - \left\lfloor \frac{x}{\operatorname{lcm}(b, c)} \right\rfloor - \left\lfloor \frac{x}{\operatorname{lcm}(a, c)} \right\rfloor + \left\lfloor \frac{x}{\operatorname{lcm}(a, b, c)} \right\rfloor$$
2. **Periodic Estimate & Snap to Multiple:** Because the divisibility pattern repeats every `abc = lcm(a, b, c)` integers with `count(abc)` ugly numbers per block, `(__int128)n * abc / count(abc)` gives a tight estimate `x` (using `__int128` to avoid overflow). Snapping `x` down to the largest multiple of `a`, `b`, or `c` (`max({x / a * a, x / b * b, x / c * c})`) lands directly on an ugly number.
3. **Local Adjustment:** Since the block estimate can be slightly off by a few positions, step forward to the next multiple of `a`, `b`, or `c` while `have < n` (incrementing `have`), or step down to `x - 1` and snap back to the previous multiple while `have > n` (decrementing `have`).

## Complexity Analysis
- **Time Complexity:** $O(\log(\max(a, b, c)))$ — Computing `lcm` values takes logarithmic time, and the estimate lands very close to the answer so the adjustment loops run only a small constant number of times.
- **Space Complexity:** $O(1)$ auxiliary space.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long ab = lcm(1LL * a, b), ac = lcm(1LL * a, c), bc = lcm(1LL * b, c), abc = lcm(ab, c);
        auto count = [&](long long x) {  // ugly numbers up to x
            return x / a + x / b + x / c - x / ab - x / bc - x / ac + x / abc;
        };

        long long x = (__int128)n * abc / count(abc);  // every abc numbers hold count(abc) ugly ones, evenly enough
        x = max({x / a * a, x / b * b, x / c * c});  // the last ugly number up to x
        long long have = count(x);
        while (have < n) {  // too few: step to the next ugly number
            x = min({x - x % a + a, x - x % b + b, x - x % c + c});
            have++;
        }
        while (have > n) {  // too many: step back to the previous one
            x--;
            x = max({x / a * a, x / b * b, x / c * c});
            have--;
        }
        return x;
    }
};

int main() {
    Solution sol;
    cout << sol.nthUglyNumber(3, 2, 3, 5) << endl;
    cout << sol.nthUglyNumber(4, 2, 3, 4) << endl;
    cout << sol.nthUglyNumber(5, 2, 11, 13) << endl;
    return 0;
}