class Solution {
public:
    vector<bool> kidsWithCandies(vector<int>& candies, int extraCandies) {
        int n = candies.size();
        int maxCandies = 0;

        for(int c : candies) {
            maxCandies = max(maxCandies, c);
        }

        vector<bool> ans(n, false);
        for(int i=0 ; i<n ; i++){
            int add = candies[i] + extraCandies;
            if(add >= maxCandies){
                ans[i] = true;
            }
        }

        return ans;
    }
};