
class Solution {
public:

    // Kahn's Algorithm
    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int>& indegree,
                         vector<int> nodes) {

        queue<int> q;

        for (int node : nodes) {
            if (indegree[node] == 0) {
                q.push(node);
            }
        }

        vector<int> order;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            order.push_back(u);

            for (int v : adj[u]) {
                indegree[v]--;

                if (indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        if (order.size() != nodes.size()) {
            return {};
        }

        return order;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign unique groups to ungrouped items
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Build graphs
        vector<vector<int>> groupGraph(m);
        vector<vector<int>> itemGraph(n);

        vector<int> groupIndegree(m, 0);
        vector<int> itemIndegree(n, 0);

        // Store items belonging to each group
        vector<vector<int>> groupItems(m);

        for (int i = 0; i < n; i++) {
            groupItems[group[i]].push_back(i);
        }

        // Step 3: Build dependency edges
        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {

                    // Same group: item dependency
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;

                } else {

                    // Different groups: group dependency
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topologically sort groups
        vector<int> groups;

        for (int i = 0; i < m; i++) {
            groups.push_back(i);
        }

        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, groups);

        if (groupOrder.empty()) {
            return {};
        }

        // Step 5: Topologically sort items inside each group
        vector<int> ans;

        for (int g : groupOrder) {

            vector<int> itemOrder =
                topoSort(itemGraph, itemIndegree, groupItems[g]);

            if (itemOrder.size() != groupItems[g].size()) {
                return {};
            }

            for (int item : itemOrder) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
