
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degree;

        adj.reserve(pairs.size() * 2);
        degree.reserve(pairs.size() * 2);

        // Build directed graph and calculate outdegree - indegree.
        for (const auto& p : pairs) {
            int u = p[0];
            int v = p[1];

            adj[u].push_back(v);
            degree[u]++;
            degree[v]--;
        }

        // Find Eulerian path starting vertex.
        int start = pairs[0][0];

        for (const auto& [node, diff] : degree) {
            if (diff == 1) {
                start = node;
                break;
            }
        }

        // Iterative Hierholzer's algorithm.
        vector<int> st;
        vector<int> path;

        st.push_back(start);

        while (!st.empty()) {
            int u = st.back();

            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push_back(v);
            } else {
                path.push_back(u);
                st.pop_back();
            }
        }

        reverse(path.begin(), path.end());

        // Convert vertex path into directed edges.
        vector<vector<int>> ans;
        ans.reserve(pairs.size());

        for (int i = 0; i + 1 < (int)path.size(); i++) {
            ans.push_back({path[i], path[i + 1]});
        }

        return ans;
    }
};
