/*
# 141. Linked List Cycle

- **Difficulty:** Easy
- **Topic:** Hash Table, Linked List, Two Pointers
- **Language:** C++ (C++20)
- **LeetCode Link:** [Linked List Cycle](https://leetcode.com/problems/linked-list-cycle/)

## Problem Statement
Given `head`, the head of a linked list, determine if the linked list has a cycle in it.
There is a cycle in a linked list if there is some node in the list that can be reached again by continuously following the `next` pointer. Internally, `pos` is used to denote the index of the node that tail's `next` pointer is connected to. Note that `pos` is not passed as a parameter.
Return `true` if there is a cycle in the linked list. Otherwise, return `false`.

## Intuition & Approach
1. **Floyd's Tortoise and Hare (Fast & Slow Pointers):** Place both `slow` and `fast` pointers at `head`. On each step, advance `slow` by one node and `fast` by two nodes while `fast != nullptr && fast->next != nullptr`.
2. **Cycle Detection Guarantee:** If the list is acyclic, `fast` reaches the end (`nullptr`) and the loop exits with `false`. If a cycle exists, both pointers eventually enter the cycle; inside a loop of length $L$, the relative speed of `fast` with respect to `slow` is 1 node per step, so `fast` is guaranteed to lap and meet `slow` (`slow == fast`), returning `true`.

## Complexity Analysis
- **Time Complexity:** $O(N)$ — In an acyclic list `fast` traverses at most $N$ nodes; in a cyclic list both pointers meet within one full cycle after entering the loop.
- **Space Complexity:** $O(1)$ — Only two pointer variables are used.
*/

#include <bits/stdc++.h>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    bool hasCycle(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
            if (slow == fast) {
                return true;
            }
        }
        return false;
    }
};

int main() {
    Solution sol;
    ListNode* n1 = new ListNode(3);
    ListNode* n2 = new ListNode(2);
    ListNode* n3 = new ListNode(0);
    ListNode* n4 = new ListNode(-4);
    n1->next = n2;
    n2->next = n3;
    n3->next = n4;
    n4->next = n2;  // cycle back to node 2

    cout << boolalpha << sol.hasCycle(n1) << endl;

    ListNode* acyclic = new ListNode(1);
    acyclic->next = new ListNode(2);
    cout << boolalpha << sol.hasCycle(acyclic) << endl;
    return 0;
}
