/*
# 104. Maximum Depth of Binary Tree

- **Difficulty:** Easy
- **Topic:** Tree, Depth-First Search, Breadth-First Search, Binary Tree
- **Language:** C++
- **LeetCode Link:** [Maximum Depth of Binary Tree](https://leetcode.com/problems/maximum-depth-of-binary-tree/)

## Problem Statement
Given the `root` of a binary tree, return *its maximum depth*.
A binary tree's **maximum depth** is the number of nodes along the longest path from the root node down to the farthest leaf node.

## Intuition & Approach
1. **Post-Order Depth Aggregation:** An empty tree (`!root`) has depth `0`. For any non-null node, its maximum depth is `1` (the node itself) plus the greater of the maximum depths of its left and right subtrees.
2. **Direct Recursion:** `1 + max(maxDepth(root->left), maxDepth(root->right))` computes the answer cleanly in a single bottom-up pass.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each of the $N$ nodes in the tree is visited once.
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
    int maxDepth(TreeNode* root) {
        if (!root) {
            return 0;
        }
        return 1 + max(maxDepth(root->left), maxDepth(root->right));
    }
};

int main() {
    Solution sol;
    TreeNode* root = new TreeNode(
        3,
        new TreeNode(9),
        new TreeNode(20, new TreeNode(15), new TreeNode(7))
    );
    cout << sol.maxDepth(root) << endl;
    return 0;
}