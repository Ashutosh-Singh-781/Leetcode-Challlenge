/*
# 3947. Maximum Sale Items

- **Difficulty:** Hard
- **Topic:** Array, Greedy, Heap (Priority Queue), Number Theory
- **Language:** C++
- **LeetCode Link:** [LeetCode Problem](https://leetcode.com/problems/)

## Problem Statement
You are given a list of `items`, where each item is represented as `[factor, price]`, along with an integer `budget`. Buying or unlocking a copy of an item with `factor` provides additional sale items / copies across multiples of `factor` within `budget`. Return the maximum number of items obtainable within `budget`.

## Intuition & Approach
1. **Baseline Price & Candidate Filtering:** Track the minimum item price `cheapest` and count how many items share each `factor` in `have[f]`. Only items with `price < 2 * cheapest` can beat buying pairs/copies using the cheapest item, so push `{price, factor}` for those candidates into a min-heap in $O(N)$ time.
2. **Lazy Multiple Counting & Greedy Pair Acquisition:** Initialize `deals[f] = -1` so multiples of `factor` are summed on demand (`for (int multiple = factor; multiple <= n; multiple += factor)`), starting from `-1` to exclude the item's own self-count. Pop the lowest-price affordable candidate, take up to `pairs = min(deals[factor], budget / price)` pairs, add `2 * pairs` to `copies`, and deduct `pairs * price` from `budget`.
3. **Remaining Budget Sweep:** Once no qualifying deal is affordable, spend any leftover `budget` on `budget / cheapest` additional copies and return the total.

## Complexity Analysis
- **Time Complexity:** $O(N \log N)$ — Heap construction takes $O(N)$, each heap pop/push takes $O(\log N)$, and summing multiples across all factors is bounded by harmonic series $O(N \log N)$.
- **Space Complexity:** $O(N)$ for the `have`, `deals`, and priority queue containers.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size(), cheapest = INT_MAX;
        vector<int> have(n + 1);  // have[f]: items with factor f
        for (auto& item : items) {
            have[item[0]]++;
            cheapest = min(cheapest, item[1]);
        }
        vector<int> deals(n + 1, -1);  // counted when an item is reached

        vector<pair<int, int>> worth;
        for (auto& item : items)
            if (item[1] < 2 * cheapest) worth.emplace_back(item[1], item[0]);
        priority_queue heap(greater<>(), std::move(worth));  // built in O(n)
        int copies = 0;
        while (!heap.empty() && heap.top().first <= budget) {  // the cheapest deal left is affordable
            auto [price, factor] = heap.top();
            heap.pop();
            if (deals[factor] < 0)  // from -1: the item itself is not a deal
                for (int multiple = factor; multiple <= n; multiple += factor)
                    deals[factor] += have[multiple];
            int pairs = min(deals[factor], budget / price);
            copies += 2 * pairs;
            budget -= pairs * price;
        }
        return copies + budget / cheapest;
    }
};

int main() {
    Solution sol;
    vector<vector<int>> items = {{1, 2}, {2, 3}, {3, 5}};
    int budget = 10;
    cout << sol.maximumSaleItems(items, budget) << endl;
    return 0;
}