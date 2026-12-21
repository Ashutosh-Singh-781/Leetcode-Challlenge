/*
# 144. Binary Tree Preorder Traversal

- **Difficulty:** Easy
- **Topic:** Stack, Tree, Depth-First Search, Binary Tree
- **Language:** C++ (C++20)
- **LeetCode Link:** [Binary Tree Preorder Traversal](https://leetcode.com/problems/binary-tree-preorder-traversal/)

## Problem Statement
Given the `root` of a binary tree, return *the preorder traversal of its nodes' values*.
Preorder traversal visits nodes in **Root -> Left -> Right** order.

## Intuition & Approach
1. **Recursive DFS:** If `root` is null, return immediately. Otherwise, record `root->val` in `ans` first, then recursively traverse `root->left`, followed by `root->right`.
2. **Shared Output Buffer:** Passing `ans` by reference avoids allocating intermediate vectors at every recursive frame.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each of the $N$ nodes in the tree is visited once.
- **Space Complexity:** $O(H)$ for the recursion call stack (excluding `ans`), where $H$ is the tree height ($O(N)$ worst-case for a skewed tree, $O(\log N)$ for a balanced tree).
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
    void preorder(TreeNode* root, vector<int>& ans) {
        if (!root) return;

        ans.push_back(root->val);
        preorder(root->left, ans);
        preorder(root->right, ans);
    }

    vector<int> preorderTraversal(TreeNode* root) {
        vector<int> ans;
        preorder(root, ans);
        return ans;
    }
};

int main() {
    Solution sol;
    TreeNode* root = new TreeNode(1, nullptr, new TreeNode(2, new TreeNode(3), nullptr));
    vector<int> res = sol.preorderTraversal(root);
    for (size_t i = 0; i < res.size(); ++i) {
        cout << res[i] << (i + 1 < res.size() ? " " : "");
    }
    cout << "\n";
    return 0;
}
