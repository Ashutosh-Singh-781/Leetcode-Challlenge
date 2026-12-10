/*
# 101. Symmetric Tree

- **Difficulty:** Easy
- **Topic:** Tree, Depth-First Search, Breadth-First Search, Binary Tree
- **Language:** C++
- **LeetCode Link:** [Symmetric Tree](https://leetcode.com/problems/symmetric-tree/)

## Problem Statement
Given the `root` of a binary tree, check whether it is a mirror of itself (i.e., symmetric around its center).

## Intuition & Approach
1. **Mirror Recursion:** A tree is symmetric if its left and right subtrees are mirror images of each other. Two subtrees `l` and `r` mirror each other when both are `nullptr`, or both are non-null with `l->val == r->val`, `l->left` mirrors `r->right`, and `l->right` mirrors `r->left`.
2. **Base & Mismatch Checks:** If `root == nullptr`, return `true`. In `solve(l, r)`, handle both-null (`true`), one-null (`false`), and value mismatch (`false`) before recursing on outer (`l->left`, `r->right`) and inner (`l->right`, `r->left`) pairs.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each of the $N$ nodes in the tree is visited at most once.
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
    bool isSymmetric(TreeNode* root) {
        if (root == nullptr) return true;
        return solve(root->left, root->right);
    }

    bool solve(TreeNode* l, TreeNode* r) {
        if (l == nullptr && r == nullptr) return true;
        if (l == nullptr || r == nullptr) return false;
        if (l->val != r->val) return false;

        return solve(l->left, r->right) && solve(l->right, r->left);
    }
};

int main() {
    Solution sol;
    TreeNode* root = new TreeNode(
        1,
        new TreeNode(2, new TreeNode(3), new TreeNode(4)),
        new TreeNode(2, new TreeNode(4), new TreeNode(3))
    );
    cout << boolalpha << sol.isSymmetric(root) << endl;
    return 0;
}