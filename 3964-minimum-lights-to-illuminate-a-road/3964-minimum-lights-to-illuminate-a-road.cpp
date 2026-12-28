class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        
        // Step 1: Mark intervals covered by existing working bulbs
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left]++;
                diff[right + 1]--;
            }
        }
        
        int ans = 0;
        int curr = 0;
        
        // Step 2: Greedily cover unilluminated positions
        for (int i = 0; i < n; ++i) {
            curr += diff[i];
            if (curr == 0) {
                // Place a new bulb at i + 1 to cover [i, i + 1, i + 2]
                ans++;
                // Skip i + 1 and i + 2 while keeping prefix sum `curr` accurate
                if (i + 1 < n) curr += diff[i + 1];
                if (i + 2 < n) curr += diff[i + 2];
                i += 2; // Loop's ++i will move it to i + 3
            }
        }
        
        return ans;
    }
};