/*
# 100. Same Tree

- **Difficulty:** Easy
- **Topic:** Tree, Depth-First Search, Breadth-First Search, Binary Tree
- **Language:** C++
- **LeetCode Link:** [Same Tree](https://leetcode.com/problems/same-tree/)

## Problem Statement
Given the roots of two binary trees `p` and `q`, write a function to check if they are the same or not.
Two binary trees are considered the same if they are structurally identical, and the nodes have the same value.

## Intuition & Approach
1. **Structural & Value Recursion:** Two trees are identical at their roots if both are null, or both are non-null with equal values and recursively identical left and right subtrees.
2. **Short-Circuit Evaluation:** Checking `!p && !q` first handles empty/leaf boundaries, `!p || !q` catches structural mismatches immediately, and `p->val == q->val && isSameTree(p->left, q->left) && isSameTree(p->right, q->right)` short-circuits as soon as any discrepancy is found.

## Complexity Analysis
- **Time Complexity:** $O(\min(N, M))$ where $N$ and $M$ are the number of nodes in `p` and `q`, since comparison stops at the first mismatch or once the smaller tree is exhausted.
- **Space Complexity:** $O(\min(H_p, H_q))$ for the recursion call stack, where $H_p$ and $H_q$ are the heights of the two trees ($O(\min(N, M))$ worst-case for skewed trees).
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
    bool isSameTree(TreeNode* p, TreeNode* q) {
        if (!p && !q) return true;
        if (!p || !q) return false;
        return p->val == q->val && isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
    }
};

int main() {
    Solution sol;
    TreeNode* p = new TreeNode(1, new TreeNode(2), new TreeNode(3));
    TreeNode* q = new TreeNode(1, new TreeNode(2), new TreeNode(3));
    cout << boolalpha << sol.isSameTree(p, q) << endl;
    return 0;
}