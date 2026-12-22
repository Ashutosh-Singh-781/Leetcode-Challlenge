/*
# 145. Binary Tree Postorder Traversal

- **Difficulty:** Easy
- **Topic:** Stack, Tree, Depth-First Search, Binary Tree
- **Language:** C++ (C++20)
- **LeetCode Link:** [Binary Tree Postorder Traversal](https://leetcode.com/problems/binary-tree-postorder-traversal/)

## Problem Statement
Given the `root` of a binary tree, return *the postorder traversal of its nodes' values*.
Postorder traversal visits nodes in **Left -> Right -> Root** order.

## Intuition & Approach
1. **Recursive Post-Order DFS:** If `root` is `nullptr`, return immediately. Otherwise, recursively traverse `root->left`, then `root->right`, and append `root->val` last.
2. **Note on Instance State:** Storing `a` as a member variable works for a single call on LeetCode, though in standalone/multi-call usage it is safer to clear `a` at the start of `postorderTraversal` (or pass a local vector by reference) so previous calls do not leak stale values.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each of the $N$ nodes in the tree is visited once.
- **Space Complexity:** $O(H)$ for the recursion call stack (excluding `a`), where $H$ is the tree height ($O(N)$ worst-case for a skewed tree, $O(\log N)$ for a balanced tree).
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
    vector<int> a;

    vector<int> postorderTraversal(TreeNode* root) {
        a.clear();
        abc(root);
        return a;
    }

    void abc(TreeNode* root) {
        if (root == nullptr) {
            return;
        }
        abc(root->left);
        abc(root->right);
        a.push_back(root->val);
    }
};

int main() {
    Solution sol;
    TreeNode* root = new TreeNode(1, nullptr, new TreeNode(2, new TreeNode(3), nullptr));
    vector<int> res = sol.postorderTraversal(root);
    for (size_t i = 0; i < res.size(); ++i) {
        cout << res[i] << (i + 1 < res.size() ? " " : "");
    }
    cout << "\n";
    return 0;
}
