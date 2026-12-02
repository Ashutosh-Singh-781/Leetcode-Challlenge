/*
# 1202. Smallest String With Swaps

- **Difficulty:** Medium
- **Topic:** Hash Table, String, Depth-First Search, Breadth-First Search, Union Find (DSU), Sorting
- **Language:** C++ (C++20)
- **LeetCode Link:** [Smallest String With Swaps](https://leetcode.com/problems/smallest-string-with-swaps/)

## Problem Statement
You are given a string `s`, and an array of `pairs` of indices in the string where `pairs[i] = [a, b]` indicates that you can swap the characters at those two indices in the string **any** number of times.
Return the lexicographically smallest string that `s` can be changed to after using the swaps.

## Intuition & Approach
1. **Connected Index Components via DSU:** Because swaps between allowed index pairs can be chained arbitrarily many times, indices connected by paths of `pairs` form a connected component within which characters can be freely permuted. Use Disjoint Set Union (with path halving and union by rank) to group indices by component leader.
2. **Sort Characters Descending per Component:** Collect all characters belonging to each component `root` into `letters[root]`. Sorting each `letters[root]` in descending order (`greater{}`) places the lexicographically smallest characters at the back of the string/vector so they can be popped in $O(1)$ amortized time.
3. **Greedy Placement Left-to-Right:** Iterate `i` from `0` to `n - 1` and assign the smallest remaining character from `letters[root[i]].back()` to `s[i]`, popping it afterward.

## Complexity Analysis
- **Time Complexity:** $O(N \log N + P \cdot \alpha(N))$ where $N$ is the length of `s` and $P$ is the number of `pairs`, dominated by sorting the characters across all connected components.
- **Space Complexity:** $O(N)$ for the DSU structures, component roots, and grouped character strings.
*/

#include <bits/stdc++.h>
using namespace std;

class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) : parent(n), rank(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    }

    void unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return;
        if (rank[x] < rank[y]) swap(x, y);
        parent[y] = x;  // lower tree goes under the higher one
        if (rank[x] == rank[y]) rank[x]++;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        DSU dsu(n);
        for (auto& pair : pairs) dsu.unite(pair[0], pair[1]);

        vector<int> root(n);  // root[i]: the root of i's group
        vector<string> letters(n);  // letters[root]: the letters of its group
        for (int i = 0; i < n; i++) letters[root[i] = dsu.find(i)] += s[i];
        for (auto& chars : letters) ranges::sort(chars, greater{});  // the smallest letter ends on top
        for (int i = 0; i < n; i++) {
            s[i] = letters[root[i]].back();
            letters[root[i]].pop_back();
        }
        return s;
    }
};

int main() {
    Solution sol;
    string s = "dcab";
    vector<vector<int>> pairs = {{0, 3}, {1, 2}};
    cout << sol.smallestStringWithSwaps(s, pairs) << endl;
    return 0;
}