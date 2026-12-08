/*
# 94. Binary Tree Inorder Traversal

- **Difficulty:** Easy
- **Topic:** Stack, Tree, Depth-First Search, Binary Tree
- **Language:** C++
- **LeetCode Link:** [Binary Tree Inorder Traversal](https://leetcode.com/problems/binary-tree-inorder-traversal/)

## Problem Statement
Given the `root` of a binary tree, return *the inorder traversal of its nodes' values*.
Inorder traversal visits nodes in **Left -> Root -> Right** order.

## Intuition & Approach
1. **Explicit Call Stack Simulation:** Recursive inorder traversal descends along left children until `nullptr`, processes the node, then moves to the right subtree. An explicit `stack<TreeNode*>` (`todo`) replicates this exact control flow without recursion overhead.
2. **Left-Spine Push, Pop-Visit, Right-Step:**
   - While `root` is non-null or `todo` is non-empty, push all left descendants (`while (root) { todo.push(root); root = root->left; }`).
   - Pop the most recently pushed ancestor (`root = todo.top(); todo.pop();`), append `root->val` to `nodes`, and redirect `root = root->right` to traverse its right subtree.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each of the $N$ nodes is pushed and popped from `todo` once.
- **Space Complexity:** $O(H)$ where $H$ is the tree height ($O(N)$ worst-case for a skewed tree, $O(\log N)$ for a balanced tree).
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
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> nodes;
        stack<TreeNode*> todo;
        while (root || !todo.empty()) {
            while (root) {
                todo.push(root);
                root = root->left;
            }
            root = todo.top();
            todo.pop();
            nodes.push_back(root->val);
            root = root->right;
        }
        return nodes;
    }
};

int main() {
    Solution sol;
    TreeNode* root = new TreeNode(1, nullptr, new TreeNode(2, new TreeNode(3), nullptr));
    vector<int> res = sol.inorderTraversal(root);
    for (int val : res) {
        cout << val << " ";
    }
    cout << endl;
    return 0;
}