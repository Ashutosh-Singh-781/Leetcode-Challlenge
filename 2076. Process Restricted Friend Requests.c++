/*
# 2076. Process Restricted Friend Requests

- **Difficulty:** Hard
- **Topic:** Union Find (Disjoint Set Union), Graph, Bit Manipulation
- **Language:** C++
- **LeetCode Link:** [Process Restricted Friend Requests](https://leetcode.com/problems/process-restricted-friend-requests/)

## Problem Statement
You are given an integer `n` indicating that there are `n` people numbered from `0` to `n - 1`. You are also given a 0-indexed 2D integer array `restrictions`, where `restrictions[i] = [xi, yi]` means that person `xi` and person `yi` **cannot** become friends, either directly or indirectly through other people.
Initially, no one is friends with anyone. You are given a 0-indexed 2D integer array `requests`, where `requests[j] = [uj, vj]` is a friend request between person `uj` and person `vj`.
A friend request is successful if `uj` and `vj` can be friends. Each friend request is processed in the given order (`j` from `0` to `requests.length - 1`), and upon a successful request, `uj` and `vj` become direct friends with each other (merging their connected components). If a friend request is unsuccessful, do nothing.
Return a boolean array `result`, where each `result[j]` is `true` if the `j`-th friend request is successful, or `false` otherwise.

## Intuition & Approach
1. **Connected Components via Disjoint Set Union (DSU):** Friends form connected components. For each component leader `root`, we track two bitsets:
   - `friends[root]`: bit set for every person currently in `root`'s connected component.
   - `banned[root]`: bit set for every person who has a restriction with at least one member of `root`'s connected component.
2. **Compatibility & Merging:** For a request `[a, b]`, find their component leaders `u = find(a)` and `v = find(b)`. If `u == v`, they are already friends (`ok = true`). Otherwise, merging `u` and `v` violates a restriction if and only if someone in `friends[u]` is banned for `v`'s group or someone in `friends[v]` is banned for `u`'s group—equivalently, `(friends[u] & banned[v]).none()` (since `banned` is symmetric, checking `friends[u] & banned[v]` suffices).
3. **Union Update:** When `ok` is true, merge `v` under `u` (`parent[v] = u`) and union their member and ban bitsets (`friends[u] |= friends[v]`, `banned[u] |= banned[v]`).

## Complexity Analysis
- **Time Complexity:** $O(R + Q \cdot \alpha(N) + Q \cdot (N / W))$ where $R$ is the number of restrictions, $Q$ is the number of requests, $\alpha$ is the inverse Ackermann function, and $W$ is the word size (`bitset` operations run in $O(N / 64)$).
- **Space Complexity:** $O(N + N \cdot (N / W))$ for `parent` and the `friends` / `banned` bitsets across `n` components.
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
        auto find = [&](int i) {
            while (parent[i] != i) i = parent[i] = parent[parent[i]];
            return i;
        };

        vector<bitset<1000>> friends(n), banned(n);  // friends[b]: the group of leader b, bit i is person i
        for (int i = 0; i < n; i++) friends[i].set(i);
        for (auto& restriction : restrictions) {  // banned[b]: everyone that group cannot take in
            int x = restriction[0], y = restriction[1];
            banned[x].set(y);
            banned[y].set(x);
        }

        vector<bool> result;
        for (auto& request : requests) {
            int u = find(request[0]), v = find(request[1]);
            bool ok = (friends[u] & banned[v]).none();  // nobody in one group is banned for the other
            if (ok) {
                parent[v] = u;  // the two groups join
                friends[u] |= friends[v];
                banned[u] |= banned[v];
            }
            result.push_back(ok);
        }
        return result;
    }
};

int main() {
    Solution sol;
    int n = 5;
    vector<vector<int>> restrictions = {{0, 1}, {1, 2}, {2, 3}};
    vector<vector<int>> requests = {{0, 4}, {1, 2}, {3, 1}, {3, 4}};
    vector<bool> ans = sol.friendRequests(n, restrictions, requests);
    for (bool b : ans) {
        cout << (b ? "true" : "false") << " ";
    }
    cout << endl;
    return 0;
}