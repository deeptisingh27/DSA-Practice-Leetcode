class Solution {
public:
    int subarraysDivByK(vector<int>& nums, int k) {
        unordered_map<int,int> mp; //<prefixSum , frequency>
        mp[0] = 1;
        
        int currSum=0 , ans=0;

        for(int i : nums){
            currSum += i;

            int rem = ((currSum % k) + k) % k; //normalize remainder to handle negative prefix sums

            ans += mp[rem]; //add all previous prefix sums with the same remainder

            mp[rem]++;
        }   

        return ans;
    }
};