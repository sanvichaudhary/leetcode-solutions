class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = m++;
        }

        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < n; i++) {
            for (int j : beforeItems[i]) {
                itemGraph[j].push_back(i);
                itemIndegree[i]++;

                if (group[i] != group[j]) {
                    groupGraph[group[j]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topo(itemGraph, itemIndegree);
        vector<int> groupOrder = topo(groupGraph, groupIndegree);

        if (itemOrder.size() != n || groupOrder.size() != m)
            return {};

        vector<vector<int>> groupedItems(m);

        for (int i : itemOrder)
            groupedItems[group[i]].push_back(i);

        vector<int> ans;

        for (int g : groupOrder) {
            for (int i : groupedItems[g])
                ans.push_back(i);
        }

        return ans;
    }

    vector<int> topo(vector<vector<int>>& graph, vector<int>& indegree) {
        queue<int> q;
        vector<int> order;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            order.push_back(u);

            for (int v : graph[u]) {
                indegree[v]--;

                if (indegree[v] == 0)
                    q.push(v);
            }
        }

        return order;
    }
};