class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        //T.C = O(n) , S.C = O(1)

        long long totalSum = 0;
        for(int nums : nums){
            totalSum += nums;
        }

        int n = nums.size();
        long long minDiff = INT_MAX;
        int bestIdx = 0;
        long long sum1 = 0;

        for(int i=0 ; i<n ; i++){
            int len1 = i+1;
            int len2 = n-i-1;

            sum1 += nums[i];
            long long sum2 = totalSum - sum1;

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