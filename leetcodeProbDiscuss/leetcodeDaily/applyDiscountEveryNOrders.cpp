#include <bits/stdc++.h>
using namespace std;

// Simulation
/// Let P be the number of products (the length of products and prices), and M be the number of items in a customer's order (the length of product and amount).
///
/// Time complexity: O(P) for initialization; O(M) per getBill() call.
///
/// Initializing the Cashier class involves inserting P product-price pairs into a hash map, which takes O(P) time on average. Each call to getBill() iterates over M items, performing O(1) average-time hash map lookups and arithmetic operations, taking O(M) time in total.
///
/// Space complexity: O(P) for initialization; O(1) auxiliary space per getBill() call.
///
/// The hash map stores P key-value pairs representing the product prices, consuming O(P) auxiliary space. Each call to getBill() uses only O(1) additional space for loop counters and running totals.
class Cashier
{
private:
    unordered_map<int, int> price;
    int n, discount;
    int custom_id;

public:
    Cashier(int _n, int _d, vector<int> &products, vector<int> &prices)
        : n(_n), discount(_d), custom_id(0)
    {
        for (int i = 0; i < products.size(); ++i)
        {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount)
    {
        ++custom_id;
        double payment = 0;
        for (int i = 0; i < product.size(); ++i)
        {
            payment += price[product[i]] * amount[i];
        }
        if (custom_id % n == 0)
        {
            payment -= payment * discount / 100;
        }
        return payment;
    }
};

int main()
{

    vector<int> products = {1, 2, 3, 4, 5, 6, 7};
    vector<int> prices = {100, 200, 300, 400, 300, 200, 100};
    Cashier cashier(3, 50, products, prices);

    cout << cashier.getBill({1, 2}, {1, 2}) << '\n';                                  // 500.0 (1st customer, no discount)
    cout << cashier.getBill({3, 7}, {10, 10}) << '\n';                                // 4000.0 (2nd customer, no discount)
    cout << cashier.getBill({1, 2, 3, 4, 5, 6, 7}, {1, 1, 1, 1, 1, 1, 1}) << '\n';    // 800.0 (3rd customer, 50% discount)
    cout << cashier.getBill({4}, {10}) << '\n';                                       // 4000.0 (4th customer, no discount)
    cout << cashier.getBill({7, 3}, {10, 10}) << '\n';                                // 4000.0 (5th customer, no discount)
    cout << cashier.getBill({7, 5, 3, 1, 6, 4, 2}, {10, 10, 10, 9, 9, 9, 7}) << '\n'; // 7350.0 (6th customer, 50% discount)
    cout << cashier.getBill({2, 3, 5}, {5, 3, 2}) << '\n';                            // 2500.0 (7th customer, no discount)

    return 0;
}