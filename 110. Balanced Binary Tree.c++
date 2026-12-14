/*
# 110. Balanced Binary Tree

- **Difficulty:** Easy
- **Topic:** Tree, Depth-First Search, Binary Tree
- **Language:** C++ (C++20)
- **LeetCode Link:** [Balanced Binary Tree](https://leetcode.com/problems/balanced-binary-tree/)

## Problem Statement
Given a binary tree, determine if it is **height-balanced**.
For this problem, a height-balanced binary tree is defined as:
- A binary tree in which the left and right subtrees of *every* node differ in height by **no more than 1**.

## Intuition & Approach
1. **Bottom-Up Height with Sentinel Failure (`-1`):** Computing subtree heights top-down repeatedly re-evaluates heights and runs in $O(N^2)$ worst case. Instead, return `-1` from `dfsHeight` as a sentinel meaning "this subtree is unbalanced," propagating `-1` upward immediately so no extra work is wasted.
2. **Height & Balance Check:** For a non-null `node`, compute `leftHeight` and `rightHeight`. If either is `-1` or `abs(leftHeight - rightHeight) > 1`, return `-1`. Otherwise return `1 + max(leftHeight, rightHeight)`. The whole tree is balanced iff `dfsHeight(root) != -1`.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each node is visited once in a single post-order traversal.
- **Space Complexity:** $O(H)$ for the recursion call stack, where $H$ is the height of the tree ($O(N)$ worst-case for a skewed tree, $O(\log N)$ for a balanced tree).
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
    bool isBalanced(TreeNode* root) {
        return dfsHeight(root) != -1;
    }

private:
    int dfsHeight(TreeNode* node) {
        if (!node) return 0;

        int leftHeight = dfsHeight(node->left);
        if (leftHeight == -1) return -1;

        int rightHeight = dfsHeight(node->right);
        if (rightHeight == -1) return -1;

        if (abs(leftHeight - rightHeight) > 1) return -1;

        return 1 + max(leftHeight, rightHeight);
    }
};

int main() {
    Solution sol;
    TreeNode* balanced = new TreeNode(
        3,
        new TreeNode(9),
        new TreeNode(20, new TreeNode(15), new TreeNode(7))
    );
    cout << boolalpha << sol.isBalanced(balanced) << endl;

    TreeNode* unbalanced = new TreeNode(
        1,
        new TreeNode(2, new TreeNode(3, new TreeNode(4), new TreeNode(4)), new TreeNode(3)),
        new TreeNode(2)
    );
    cout << boolalpha << sol.isBalanced(unbalanced) << endl;
    return 0;
}