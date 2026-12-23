/*
# 160. Intersection of Two Linked Lists

- **Difficulty:** Easy
- **Topic:** Hash Table, Linked List, Two Pointers
- **Language:** C++ (C++20)
- **LeetCode Link:** [Intersection of Two Linked Lists](https://leetcode.com/problems/intersection-of-two-linked-lists/)

## Problem Statement
Given the heads of two singly linked-lists `headA` and `headB`, return *the node at which the two lists intersect*. If the two linked lists have no intersection at all, return `nullptr`.
The test cases are generated such that there are no cycles anywhere in the entire linked structure.
Note that the linked lists must retain their original structure after the function returns.

## Intuition & Approach
1. **Nested Pointer Comparison (Brute Force):** For each node in list A (`headA`), scan through every node in list B (`temp` starting at `headB`) and check pointer identity (`headA == temp`). The first matching node address is the intersection; if the outer loop finishes without a match, return `nullptr`.
2. **Optimal Alternative Note:** While this nested scan preserves the submitted logic and uses $O(1)$ space, the standard two-pointer switch technique (`ptrA` and `ptrB` jumping to the opposite head upon reaching `nullptr`) finds the intersection in $O(M + N)$ time with $O(1)$ space.

## Complexity Analysis
- **Time Complexity:** $O(M \cdot N)$ where $M$ and $N$ are the lengths of list A and list B.
- **Space Complexity:** $O(1)$ auxiliary space.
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
    ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
        ListNode* temp;
        while (headA != nullptr) {
            temp = headB;
            while (temp != nullptr) {
                if (headA == temp) {
                    return headA;
                }
                temp = temp->next;
            }
            headA = headA->next;
        }
        return nullptr;
    }
};

int main() {
    Solution sol;
    ListNode* common = new ListNode(8);
    common->next = new ListNode(4);
    common->next->next = new ListNode(5);

    ListNode* headA = new ListNode(4);
    headA->next = new ListNode(1);
    headA->next->next = common;

    ListNode* headB = new ListNode(5);
    headB->next = new ListNode(6);
    headB->next->next = new ListNode(1);
    headB->next->next->next = common;

    ListNode* res = sol.getIntersectionNode(headA, headB);
    cout << (res ? to_string(res->val) : "nullptr") << endl;
    return 0;
}
