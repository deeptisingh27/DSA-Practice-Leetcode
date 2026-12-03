class Solution {
public:
    vector<int> topologicalSort(const vector<vector<int>>& adj, vector<int>& indegree) {
        int n = adj.size();
        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> result;
        result.reserve(n);
        
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            result.push_back(curr);
            
            for (int next : adj[curr]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }
        
        return result.size() == n ? result : vector<int>{};
    }
    
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Assign unique group IDs to items with group == -1
        int totalGroups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = totalGroups++;
            }
        }
        
        // 2. Build item-level and group-level dependency graphs
        vector<vector<int>> itemAdj(n);
        vector<int> itemIndegree(n, 0);
        
        vector<vector<int>> groupAdj(totalGroups);
        vector<int> groupIndegree(totalGroups, 0);
        
        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                // Item dependency
                itemAdj[prev].push_back(curr);
                itemIndegree[curr]++;
                
                // Group dependency (only if items belong to different groups)
                if (group[prev] != group[curr]) {
                    groupAdj[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }
        
        // 3. Topologically sort both graphs
        vector<int> sortedGroups = topologicalSort(groupAdj, groupIndegree);
        if (sortedGroups.empty()) return {};
        
        vector<int> sortedItems = topologicalSort(itemAdj, itemIndegree);
        if (sortedItems.empty()) return {};
        
        // 4. Bucket sorted items into their groups
        vector<vector<int>> groupToItems(totalGroups);
        for (int item : sortedItems) {
            groupToItems[group[item]].push_back(item);
        }
        
        // 5. Assemble final result in valid group order
        vector<int> ans;
        ans.reserve(n);
        for (int grp : sortedGroups) {
            for (int item : groupToItems[grp]) {
                ans.push_back(item);
            }
        }
        
        return ans;
    }
};