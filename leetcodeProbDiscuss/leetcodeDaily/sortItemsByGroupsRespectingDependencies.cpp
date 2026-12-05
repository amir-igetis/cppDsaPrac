#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>

using namespace std;

class Solution
{
public:
    vector<int> sortItems(int n, int m, vector<int> &group, vector<vector<int>> &beforeItems)
    {
        // 1. Give ungrouped items (-1) their own unique group ID
        for (int i = 0; i < n; ++i)
        {
            if (group[i] == -1)
            {
                group[i] = m++;
            }
        }

        // Build item graph and group graph
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);
        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // For each item i, every prev in beforeItems[i] must come BEFORE i
        for (int i = 0; i < n; ++i)
        {
            for (int prev : beforeItems[i])
            {
                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                int prevGroup = group[prev];
                int currGroup = group[i];
                if (prevGroup != currGroup)
                {
                    groupGraph[prevGroup].push_back(currGroup);
                    groupIndegree[currGroup]++;
                }
            }
        }

        // 2. Topological sort on items and groups
        vector<int> sortedItems = topoSort(itemGraph, itemIndegree, n);
        vector<int> sortedGroups = topoSort(groupGraph, groupIndegree, m);

        if (sortedItems.empty() || sortedGroups.empty())
        {
            return {};
        }

        // 3. Group sorted items according to their item topological order
        unordered_map<int, vector<int>> groupToItems;
        for (int item : sortedItems)
        {
            groupToItems[group[item]].push_back(item);
        }

        // 4. Assemble final answer following sorted group order
        vector<int> result;
        result.reserve(n);
        for (int grp : sortedGroups)
        {
            auto it = groupToItems.find(grp);
            if (it != groupToItems.end())
            {
                for (int item : it->second)
                {
                    result.push_back(item);
                }
            }
        }

        return result;
    }

private:
    vector<int> topoSort(const vector<vector<int>> &graph, vector<int> &indegree, int totalNodes)
    {
        queue<int> q;
        for (int i = 0; i < totalNodes; ++i)
        {
            if (indegree[i] == 0)
            {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(totalNodes);
        while (!q.empty())
        {
            int curr = q.front();
            q.pop();
            order.push_back(curr);
            for (int next : graph[curr])
            {
                if (--indegree[next] == 0)
                {
                    q.push(next);
                }
            }
        }

        return static_cast<int>(order.size()) == totalNodes ? order : vector<int>{};
    }
};

int main()
{
    int n = 8;
    int m = 2;
    vector<int> group = {-1, -1, 1, 0, 0, 1, 0, -1};
    vector<vector<int>> beforeItems = {{}, {6}, {5}, {6}, {3, 6}, {}, {}, {}};

    vector<int> result = Solution().sortItems(n, m, group, beforeItems);
    for (int item : result)
        cout << item << " ";
    cout << endl;

    return 0;
}