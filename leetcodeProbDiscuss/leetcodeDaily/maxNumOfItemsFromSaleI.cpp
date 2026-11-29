#include <bits/stdc++.h>
using namespace std;

// DP (Knapsack)

/// Let n be the length of the array items, and let budget be the given budget.
///
/// Time complexity: O(n
/// 2
///  +n⋅budget).
///
/// For each item, counting the items that satisfy the divisibility condition takes O(n) time, and updating the 0-1 knapsack states takes O(budget) time. Finally, finding the maximum over all j∈[0,budget] takes O(budget) time.
///
/// Space complexity: O(budget).
///
/// This is the space used by the dynamic programming array f.

int maximumSaleItems(vector<vector<int>> &items, int budget)
{
    vector<int> f(budget + 1, 0);
    int mn = INT_MAX;
    for (const auto &item : items)
    {
        int factor = item[0], price = item[1];
        mn = min(mn, price);
        int cnt = 0;
        for (const auto &other : items)
        {
            if (other[0] % factor == 0)
            {
                cnt++;
            }
        }
        for (int j = budget; j >= price; j--)
        {
            f[j] = max(f[j], f[j - price] + cnt);
        }
    }
    int ans = 0;
    for (int j = 0; j <= budget; j++)
    {
        ans = max(ans, f[j] + (budget - j) / mn);
    }
    return ans;
}

int main()
{
    vector<vector<int>> items = {{6, 2}, {2, 6}, {3, 4}};
    int budget = 9;
    cout << maximumSaleItems(items, budget) << endl;

    return 0;
}