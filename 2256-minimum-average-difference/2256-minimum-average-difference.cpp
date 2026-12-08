class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        //T.C = O(n) , S.C = O(1)
        
        int n = nums.size();
        
        // long long sum1 = 0;
        // long long totalSum = 0;
        // for(int nums : nums){
        //     totalSum += nums;
        // }
        vector<long long> prefix(n, 0);
        prefix[0] = nums[0];
        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i-1] + nums[i];
        }

        long long minDiff = INT_MAX;
        int bestIdx = 0;

        for(int i=0 ; i<n ; i++){
            int len1 = i+1;
            int len2 = n-i-1;

            // sum1 += nums[i];
            // long long sum2 = totalSum - sum1;
            long long sum1 = prefix[i];
            long long sum2 = prefix[n-1] - prefix[i];

            long long avg1 = sum1 / len1;
            long long avg2 = (len2 == 0) ? 0 : (sum2 / len2);
            long long avgDiff = abs(avg1 - avg2);

            if (avgDiff < minDiff) {
                minDiff = avgDiff;
                bestIdx = i;
            }
        }

        return bestIdx;
    }
};