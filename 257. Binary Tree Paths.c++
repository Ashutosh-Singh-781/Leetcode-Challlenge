/*
# 257. Binary Tree Paths

- **Difficulty:** Easy
- **Topic:** String, Backtracking, Tree, Depth-First Search, Binary Tree
- **Language:** C++ (C++20)
- **LeetCode Link:** [Binary Tree Paths](https://leetcode.com/problems/binary-tree-paths/)

## Problem Statement
Given the `root` of a binary tree, return *all root-to-leaf paths in **any order***.
A **leaf** is a node with no children.

## Intuition & Approach
1. **DFS Path Accumulation:** Pass the running path string `s` down each recursive call. At the current node, append `"->"` (only if `s` is already non-empty) followed by `to_string(root->val)`.
2. **Leaf Collection & Null Guard:** If `root` is `nullptr` (good defensive guard for empty-tree calls), return `z`. When both children are null, push `s` into `z`; otherwise recurse into non-null `left` and `right` subtrees. Clearing `z` on a top-level call (or using a private DFS helper) prevents stale paths across repeated calls.

## Complexity Analysis
- **Time Complexity:** $O(N \cdot L)$ in the worst case (e.g., a skewed tree where $L = O(N)$ string copies/concatenations occur along paths).
- **Space Complexity:** $O(H + \text{output})$ for the recursion call stack and path strings, where $H$ is the tree height.
*/

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

class Solution {
public:
    vector<string> z;

    vector<string> binaryTreePaths(TreeNode* root, string s = "") {
        if (s.empty()) {
            z.clear();
        }
        if (!root) {
            return z;
        }
        s += (s.empty() ? "" : "->") + to_string(root->val);
        if (root->left) binaryTreePaths(root->left, s);
        if (root->right) binaryTreePaths(root->right, s);
        if (root->left == nullptr && root->right == nullptr) z.push_back(s);
        return z;
    }
};

int main() {
    Solution sol;
    TreeNode* root = new TreeNode(
        1,
        new TreeNode(2, nullptr, new TreeNode(5)),
        new TreeNode(3)
    );
    vector<string> paths = sol.binaryTreePaths(root);
    for (const string& path : paths) {
        cout << path << "\n";
    }
    return 0;
}
