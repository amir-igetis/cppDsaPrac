#include <bits/stdc++.h>
using namespace std;

class DisjointSet
{
private:
    vector<int> parent;
    vector<int> size;

public:
    DisjointSet(int n)
    {
        parent.resize(n);
        size.resize(n, 1);
        for (int i = 0; i < n; i++)
        {
            parent[i] = i;
        }
    }

    int findUPar(int node)
    {
        if (node == parent[node])
        {
            return node;
        }
        return parent[node] = findUPar(parent[node]); // Path compression
    }

    void unionBySize(int u, int v)
    {
        int ulpU = findUPar(u);
        int ulpV = findUPar(v);
        if (ulpU == ulpV)
            return;

        if (size[ulpU] < size[ulpV])
        {
            parent[ulpU] = ulpV;
            size[ulpV] += size[ulpU];
        }
        else
        {
            parent[ulpV] = ulpU;
            size[ulpU] += size[ulpV];
        }
    }
};

string smallestStringWithSwaps(string s, vector<vector<int>> &pairs)
{
    int n = s.length();
    DisjointSet ds(n);

    // 1. Union all connected indices
    for (const auto &pair : pairs)
    {
        ds.unionBySize(pair[0], pair[1]);
    }

    // 2. Group characters by their component's ultimate parent in a min-heap
    unordered_map<int, priority_queue<char, vector<char>, greater<char>>> componentMap;
    for (int i = 0; i < n; i++)
    {
        int root = ds.findUPar(i);
        componentMap[root].push(s[i]);
    }

    // 3. Build the smallest string by popping the smallest available char for each index's component
    string result = "";
    result.reserve(n);
    for (int i = 0; i < n; i++)
    {
        int root = ds.findUPar(i);
        result.push_back(componentMap[root].top());
        componentMap[root].pop();
    }

    return result;
}

int main()
{
    string s = "dcab";
    vector<vector<int>> pairs = {{0, 3}, {1, 2}};
    cout << smallestStringWithSwaps(s, pairs) << endl; // Output: bacd

    return 0;
}