class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        //T.C = O(n log n) : sorting

        int n = nums.size();

        sort(nums.begin(), nums.end());

        long long X = 100000; //10^5

        //2 largest positive numbers * X
        long long option1 = 1LL * nums[n - 2] * nums[n - 1] * X;

        //2 smallest negative numbers * X
        long long option2 = 1LL * nums[0] * nums[1] * X;

        //smallest negative and largest positive elements * -X
        long long option3 = - 1LL * nums[0] * nums[n - 1] * X;

        return max({option1, option2, option3});
    }
};