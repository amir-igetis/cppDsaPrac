#include <bits/stdc++.h>
using namespace std;

// Union Find

/// Let n be the number of people, m be the length of restrictions, q be the length of requests, and α(⋅) be the inverse Ackermann function, which represents the amortized time complexity of a union-find operation with path compression and union by rank.
///
/// Time complexity: O(n+q⋅m⋅α(n)).
///
/// Initializing the union-find structure takes O(n) time. For each of the q requests, in the worst case we iterate through all m restrictions and perform findset operations, which take O(α(n)) time each.
///
/// Space complexity: O(n).
///
/// This is the auxiliary space required by the union-find structure (parent and size arrays).
// Union-find template
class UnionFind
{
public:
    vector<int> parent;
    vector<int> size;
    int n;
    // Current number of connected components
    int setCount;

public:
    UnionFind(int _n) : n(_n), setCount(_n), parent(_n), size(_n, 1)
    {
        iota(parent.begin(), parent.end(), 0);
    }

    int findset(int x)
    {
        return parent[x] == x ? x : parent[x] = findset(parent[x]);
    }

    bool unite(int x, int y)
    {
        x = findset(x);
        y = findset(y);
        if (x == y)
        {
            return false;
        }
        if (size[x] < size[y])
        {
            swap(x, y);
        }
        parent[y] = x;
        size[x] += size[y];
        --setCount;
        return true;
    }

    bool connected(int x, int y)
    {
        x = findset(x);
        y = findset(y);
        return x == y;
    }
};

vector<bool> friendRequests(int n, vector<vector<int>> &restrictions,
                            vector<vector<int>> &requests)
{
    UnionFind uf(n);
    vector<bool> ans;
    for (const auto &req : requests)
    {
        int x = uf.findset(req[0]), y = uf.findset(req[1]);
        if (x != y)
        {
            bool check = true;
            for (const auto &res : restrictions)
            {
                int u = uf.findset(res[0]), v = uf.findset(res[1]);
                if ((x == u && y == v) || (x == v && y == u))
                {
                    check = false;
                    break;
                }
            }
            if (check)
            {
                ans.push_back(true);
                uf.unite(x, y);
            }
            else
            {
                ans.push_back(false);
            }
        }
        else
        {
            ans.push_back(true);
        }
    }
    return ans;
}

int main()
{
    int n = 3;
    vector<vector<int>> restrictions = {{0, 1}};
    vector<vector<int>> requests = {{0, 2}, {2, 1}};
    vector<bool> ans = friendRequests(n, restrictions, requests);
    for (bool b : ans)
        cout << (b ? "true" : "false") << " ";

    cout << endl;

    return 0;
}