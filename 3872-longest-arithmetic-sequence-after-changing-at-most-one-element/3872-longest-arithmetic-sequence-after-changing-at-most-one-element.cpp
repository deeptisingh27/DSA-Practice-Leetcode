class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n <= 3) return n;

        vector<int> left(n, 2), right(n, 2);
        left[0] = 1;
        right[n - 1] = 1;

        int ans = 2;

        // Longest arithmetic subarray ending at i
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
            ans = max(ans, left[i]);
        }

        // Longest arithmetic subarray starting at i
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Try replacing nums[i]
        for (int i = 0; i < n; i++) {
            // Case 1: Extend left subarray
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }
            // Case 2: Extend right subarray
            if (i < n - 1) {
                ans = max(ans, right[i + 1] + 1);
            }
            // Case 3: Bridge left and right subarrays
            if (i > 0 && i < n - 1 && (nums[i + 1] - nums[i - 1]) % 2 == 0) {
                int d = (nums[i + 1] - nums[i - 1]) / 2;
                int cur = 3;

                // Can we attach the left subarray?
                if (i >= 2 && nums[i - 1] - nums[i - 2] == d) {
                    cur += left[i - 1] - 1;
                }
                // Can we attach the right subarray?
                if (i + 2 < n && nums[i + 2] - nums[i + 1] == d) {
                    cur += right[i + 1] - 1;
                }

                ans = max(ans, cur);
            }
        }

        return ans;
    }
};