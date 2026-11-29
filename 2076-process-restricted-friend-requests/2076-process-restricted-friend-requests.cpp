class Solution {
    vector<int> parent;
    
    int find(int i) {
        if (parent[i] == i)
            return i;
        return parent[i] = find(parent[i]); // Path compression
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0); // Initialize parent[i] = i
        
        vector<bool> result;
        result.reserve(requests.size());
        
        for (const auto& req : requests) {
            int rootU = find(req[0]);
            int rootV = find(req[1]);
            
            if (rootU == rootV) {
                result.push_back(true);
                continue;
            }
            
            bool canConnect = true;
            for (const auto& res : restrictions) {
                int rootX = find(res[0]);
                int rootY = find(res[1]);
                
                // Check if connecting rootU and rootV bridges restricted nodes x and y
                if ((rootX == rootU && rootY == rootV) || (rootX == rootV && rootY == rootU)) {
                    canConnect = false;
                    break;
                }
            }
            
            if (canConnect) {
                parent[rootU] = rootV; // Union the components
                result.push_back(true);
            } else {
                result.push_back(false);
            }
        }
        
        return result;
    }
};