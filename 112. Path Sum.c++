/*
# 112. Path Sum

- **Difficulty:** Easy
- **Topic:** Tree, Depth-First Search, Breadth-First Search, Binary Tree
- **Language:** C++ (C++20)
- **LeetCode Link:** [Path Sum](https://leetcode.com/problems/path-sum/)

## Problem Statement
Given the `root` of a binary tree and an integer `targetSum`, return `true` if the tree has a **root-to-leaf** path such that adding up all the values along the path equals `targetSum`.
A **leaf** is a node with no children.

## Intuition & Approach
1. **Subtract-Along-the-Path DFS:** At each visited node, subtract `root->val` from `targetSum` as we descend. If we reach a leaf (`!root->left && !root->right`), a valid root-to-leaf sum exists along this branch if and only if the remaining `targetSum` equals `root->val`.
2. **Null & Short-Circuit Handling:** An empty tree (`!root`) has no root-to-leaf path, so return `false`. At non-leaf nodes, recurse on `root->left` and `root->right` with `targetSum - root->val`, returning `left_sum || right_sum` (note: using `hasPathSum(root->left, ...) || hasPathSum(root->right, ...)` also short-circuits the right subtree if the left subtree already succeeds).

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each of the $N$ nodes is visited at most once.
- **Space Complexity:** $O(H)$ for the recursion call stack, where $H$ is the tree height ($O(N)$ worst-case for a skewed tree, $O(\log N)$ for a balanced tree).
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
    bool hasPathSum(TreeNode* root, int targetSum) {
        if (!root) {
            return false;
        }

        if (!root->left && !root->right) {
            return targetSum == root->val;
        }

        return hasPathSum(root->left, targetSum - root->val) ||
               hasPathSum(root->right, targetSum - root->val);
    }
};

int main() {
    Solution sol;
    TreeNode* root = new TreeNode(
        5,
        new TreeNode(4, new TreeNode(11, new TreeNode(7), new TreeNode(2)), nullptr),
        new TreeNode(8, new TreeNode(13), new TreeNode(4, nullptr, new TreeNode(1)))
    );
    cout << boolalpha << sol.hasPathSum(root, 22) << endl;
    cout << boolalpha << sol.hasPathSum(root, 5) << endl;
    return 0;
}
