/*
# 108. Convert Sorted Array to Binary Search Tree

- **Difficulty:** Easy
- **Topic:** Array, Divide and Conquer, Tree, Binary Search Tree, Binary Tree
- **Language:** C++ (C++20)
- **LeetCode Link:** [Convert Sorted Array to Binary Search Tree](https://leetcode.com/problems/convert-sorted-array-to-binary-search-tree/)

## Problem Statement
Given an integer array `nums` where the elements are sorted in **ascending order**, convert *it to a **height-balanced** binary search tree*.

## Intuition & Approach
1. **Middle Element as Root (Divide and Conquer):** In a sorted array, picking the middle element `nums[mid]` as the subtree root ensures roughly equal numbers of elements go into the left and right subtrees while preserving the binary search tree ordering invariant (all elements in `[left, mid - 1]` are smaller than `nums[mid]`, and all elements in `[mid + 1, right]` are larger).
2. **Overflow-Safe Midpoint & Recursive Subtrees:** Compute `mid = left + (right - left) / 2` to prevent signed integer overflow, construct `new TreeNode(nums[mid])`, and recursively build `root->left` on `[left, mid - 1]` and `root->right` on `[mid + 1, right]`. Using `ssize(nums) - 1` with `int` indices avoids `size_t` underflow when `nums` is empty.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each element in `nums` is visited once to create a `TreeNode`.
- **Space Complexity:** $O(\log N)$ for the recursion call stack (excluding the output tree of $N$ nodes), since splitting at the midpoint keeps the tree height balanced at $O(\log N)$.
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
    TreeNode* sortedArrayToBST(vector<int>& nums) {
        return helper(nums, 0, static_cast<int>(ssize(nums)) - 1);
    }

private:
    TreeNode* helper(const vector<int>& nums, int left, int right) {
        if (left > right) return nullptr;
        int mid = left + (right - left) / 2;
        TreeNode* root = new TreeNode(nums[mid]);
        root->left = helper(nums, left, mid - 1);
        root->right = helper(nums, mid + 1, right);
        return root;
    }
};

void printPreorder(TreeNode* root) {
    if (!root) return;
    cout << root->val << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

int main() {
    Solution sol;
    vector<int> nums = {-10, -3, 0, 5, 9};
    TreeNode* root = sol.sortedArrayToBST(nums);
    printPreorder(root);
    cout << endl;
    return 0;
}