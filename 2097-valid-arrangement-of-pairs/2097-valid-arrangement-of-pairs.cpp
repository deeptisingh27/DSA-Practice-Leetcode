class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> outDegree, inDegree;
        
        // Pre-allocate space to minimize hash map rehashing overhead
        adj.reserve(pairs.size());
        outDegree.reserve(pairs.size());
        inDegree.reserve(pairs.size());

        // 1. Build adjacency list and compute in/out degrees
        for (const auto& pair : pairs) {
            int u = pair[0], v = pair[1];
            adj[u].push_back(v);
            outDegree[u]++;
            inDegree[v]++;
        }

        // 2. Identify the starting node
        int startNode = pairs[0][0];
        for (const auto& [node, out] : outDegree) {
            if (out - inDegree[node] == 1) {
                startNode = node;
                break;
            }
        }

        // 3. Hierholzer's Algorithm (Iterative DFS to avoid recursion stack overflow)
        vector<int> path;
        vector<int> st = {startNode};
        
        while (!st.empty()) {
            int curr = st.back();
            if (!adj[curr].empty()) {
                int nextNode = adj[curr].back();
                adj[curr].pop_back();
                st.push_back(nextNode);
            } else {
                path.push_back(curr);
                st.pop_back();
            }
        }

        // 4. Reverse post-order traversal and convert nodes back to pairs
        reverse(path.begin(), path.end());
        
        vector<vector<int>> result;
        result.reserve(pairs.size());
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            result.push_back({path[i], path[i + 1]});
        }

        return result;
    }
};