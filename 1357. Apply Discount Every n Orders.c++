/*
# 1357. Apply Discount Every n Orders

- **Difficulty:** Medium
- **Topic:** Array, Hash Table, Design, Simulation
- **Language:** C++ (C++20)
- **LeetCode Link:** [Apply Discount Every n Orders](https://leetcode.com/problems/apply-discount-every-n-orders/)

## Problem Statement
There is a supermarket that is frequented by some number of customers and there is a product matrix where `product[i]` is the id of the $i$-th product and `prices[i]` is the price of the $i$-th product.
Implement the `Cashier` class:
- `Cashier(int n, int discount, int[] products, int[] prices)` Initializes the object with `n`, the `discount`, `products`, and `prices`.
- `double getBill(int[] product, int[] amount)` Returns the value of the bill and applies a discount if the customer is the `n`-th customer since the beginning or since the previous discount was applied. Answers within $10^{-5}$ of the actual value will be accepted as correct.

## Intuition & Approach
1. **Price Lookup Map:** In the constructor, map each product ID to its price using an `unordered_map<int, int>` (iterating paired elements with `views::zip`).
2. **Customer Counter & Subtotal:** On each `getBill` call, increment `customers` and accumulate `bill += price[id] * count` using `long long` to avoid intermediate integer overflow.
3. **Periodic Discount:** Every `n`-th customer (`customers % n == 0`), apply the percentage discount by computing `bill * (100 - discount) / 100.0`; otherwise return `bill`.

## Complexity Analysis
- **Time Complexity:** $O(P)$ in the constructor where $P$ is the number of products, and $O(M)$ per `getBill` call where $M$ is the number of items in the current order.
- **Space Complexity:** $O(P)$ to store the product-to-price hash table.
*/

#include <bits/stdc++.h>
using namespace std;

class Cashier {
    int n, discount, customers = 0;
    unordered_map<int, int> price;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) : n(n), discount(discount) {
        for (auto [id, cost] : views::zip(products, prices)) price[id] = cost;
    }

    double getBill(vector<int> product, vector<int> amount) {
        customers++;
        long long bill = 0;  // bill * 100 can be 2 * 10^10, too much for int
        for (auto [id, count] : views::zip(product, amount)) bill += price[id] * count;
        if (customers % n == 0) return bill * (100 - discount) / 100.0;
        return bill;
    }
};

int main() {
    vector<int> products = {1, 2, 3, 4, 5, 6, 7};
    vector<int> prices = {100, 200, 300, 400, 500, 600, 700};
    Cashier cashier(3, 50, products, prices);
    cout << fixed << setprecision(5);
    cout << cashier.getBill({1, 2}, {1, 2}) << endl;
    cout << cashier.getBill({3, 7}, {10, 10}) << endl;
    cout << cashier.getBill({1, 2, 3, 4, 5, 6, 7}, {1, 1, 1, 1, 1, 1, 1}) << endl;
    return 0;
}