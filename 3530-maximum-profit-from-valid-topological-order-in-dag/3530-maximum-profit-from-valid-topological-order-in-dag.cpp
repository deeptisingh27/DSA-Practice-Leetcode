class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // prereq[v] holds the bitmask of all nodes u such that there is an edge u -> v
        vector<int> prereq(n, 0);
        for (const auto& e : edges) {
            int u = e[0], v = e[1];
            prereq[v] |= (1 << u);
        }
        
        int totalStates = 1 << n;
        // Initialize dp array with -1 to distinguish unreachable states
        vector<int> dp(totalStates, -1);
        dp[0] = 0;
        
        for (int mask = 0; mask < totalStates; ++mask) {
            if (dp[mask] == -1) continue;
            
            // Position (1-based) for the next node to be added
            int pos = __builtin_popcount(mask) + 1;
            
            for (int u = 0; u < n; ++u) {
                // If u is not yet in mask and all prerequisites of u are in mask
                if (!(mask & (1 << u)) && (mask & prereq[u]) == prereq[u]) {
                    int nextMask = mask | (1 << u);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[u] * pos);
                }
            }
        }
        
        return dp[totalStates - 1];
    }
};