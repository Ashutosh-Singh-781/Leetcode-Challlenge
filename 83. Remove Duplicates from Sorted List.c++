/*
# 83. Remove Duplicates from Sorted List

- **Difficulty:** Easy
- **Topic:** Linked List
- **Language:** C++
- **LeetCode Link:** [Remove Duplicates from Sorted List](https://leetcode.com/problems/remove-duplicates-from-sorted-list/)

## Problem Statement
Given the `head` of a sorted linked list, delete all duplicates such that each element appears only once. Return *the linked list sorted as well*.

## Intuition & Approach
1. **Sorted Adjacency Property:** Because the linked list is sorted in non-decreasing order, all duplicate values are adjacent.
2. **Single-Pass Pointer Skip:** Start a pointer `temp` at `head`. While `temp` and `temp->next` exist, compare `temp->val` with `temp->next->val`:
   - If equal, bypass `temp->next` by setting `temp->next = temp->next->next` and `continue` so `temp` can also skip any further identical nodes in the run.
   - Otherwise, advance `temp = temp->next`.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — Each node in the list of length $N$ is visited once.
- **Space Complexity:** $O(1)$ — In-place pointer relinking with no extra data structures.
*/

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) : val(x), next(next) {}
};

class Solution {
public:
    ListNode* deleteDuplicates(ListNode* head) {
        ListNode* temp = head;
        while (temp && temp->next) {
            if (temp->next->val == temp->val) {
                temp->next = temp->next->next;
                continue;
            }
            temp = temp->next;
        }
        return head;
    }
};

int main() {
    Solution sol;
    ListNode* head = new ListNode(1, new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(3)))));
    ListNode* res = sol.deleteDuplicates(head);
    while (res) {
        cout << res->val << (res->next ? " -> " : "\n");
        res = res->next;
    }
    return 0;
}