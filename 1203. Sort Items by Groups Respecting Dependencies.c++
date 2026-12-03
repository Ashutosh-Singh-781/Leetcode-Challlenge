/*
# 1203. Sort Items by Groups Respecting Dependencies

- **Difficulty:** Hard
- **Topic:** Depth-First Search, Breadth-First Search, Graph, Topological Sort
- **Language:** C++ (C++20)
- **LeetCode Link:** [Sort Items by Groups Respecting Dependencies](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/)

## Problem Statement
There are `n` items each belonging to zero or one of `m` groups where `group[i]` is the group that the `i`-th item belongs to and `group[i] == -1` means the `i`-th item does not belong to any group. The items and groups are zero indexed. A group can have no item belonging to it.
Return a sorted list of the items such that:
- The items that belong to the same group are next to each other in the sorted list.
- There are some relations between these items where `beforeItems[i]` is a list containing all the items that should come before the `i`-th item in the sorted array (to the left of the `i`-th item).

Return any solution if there is more than one solution and return an empty list if there is no solution.

## Intuition & Approach
1. **Assigning Synthetic Groups:** Any ungrouped item (`group[i] < 0`) is placed into its own unique group `m + i`, expanding the total group count to `m + n`.
2. **Group-Level Precedence Graph:** For every dependency `j -> i` (`j` in `beforeItems[i]`), if `group[j] != group[i]`, then `group[j]` must precede `group[i]`. Build `beforeGroups` over all `m + n` groups.
3. **Two Topological Sorts & Stable Ordering:** Run Kahn's topological sort (`toposort`) on both `beforeItems` and `beforeGroups`. If either has a cycle, return `{}`. Otherwise, assign each group its topological position `rank[groups[r]] = r`, and apply `ranges::stable_sort` to `items` keyed by `rank[group[i]]`. Because `items` is already topologically ordered with respect to `beforeItems` and `stable_sort` preserves relative order among equal keys, items within the same group stay in valid dependency order while groups appear in valid group order.

## Complexity Analysis
- **Time Complexity:** $O((N + M) + E)$ where $N$ is the number of items, $M$ is the number of groups, and $E$ is the total number of item dependencies across `beforeItems`.
- **Space Complexity:** $O((N + M) + E)$ for adjacency lists, in-degree/waiting counts, topological queues, and group rank mappings.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
    static vector<int> toposort(const vector<vector<int>>& before) {  // before[v]: everything that must come before v
        int n = before.size();
        vector<vector<int>> after(n);  // after[u]: everything that waits for u
        vector<int> need(n), ready;  // need[v]: how many v still waits for
        for (int v = 0; v < n; ++v) {
            need[v] = before[v].size();
            for (int u : before[v])
                after[u].push_back(v);
            if (!need[v])
                ready.push_back(v);
        }
        for (int k = 0; k < (int)ready.size(); ++k)  // the list grows while we walk it
            for (int v : after[ready[k]])
                if (!--need[v])
                    ready.push_back(v);
        if ((int)ready.size() < n)
            ready.clear();  // a cycle leaves somebody waiting
        return ready;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; ++i)
            if (group[i] < 0)
                group[i] = m + i;  // an item without a group is its own group
        vector<vector<int>> beforeGroups(m + n);  // the groups that must come before each group
        for (int i = 0; i < n; ++i)
            for (int j : beforeItems[i])
                if (group[j] != group[i])
                    beforeGroups[group[i]].push_back(group[j]);

        vector<int> items = toposort(beforeItems), groups = toposort(beforeGroups);
        if (items.empty() || groups.empty())
            return {};
        vector<int> rank(m + n);
        for (int r = 0; r < m + n; ++r)
            rank[groups[r]] = r;
        ranges::stable_sort(items, {}, [&](int i) { return rank[group[i]]; });  // stable: the items of a group keep their order
        return items;
    }
};

int main() {
    Solution sol;
    int n = 8, m = 2;
    vector<int> group = {-1, -1, 1, 0, 0, 1, 0, -1};
    vector<vector<int>> beforeItems = {
        {}, {6}, {5}, {6}, {3, 6}, {}, {}, {}
    };
    vector<int> res = sol.sortItems(n, m, group, beforeItems);
    for (int x : res) {
        cout << x << " ";
    }
    cout << endl;
    return 0;
}