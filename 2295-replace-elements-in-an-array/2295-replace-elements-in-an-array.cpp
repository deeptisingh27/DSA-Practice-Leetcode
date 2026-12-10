class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> mp; //(number -> index)
        for (int i = 0; i < nums.size(); i++) {
            mp[nums[i]] = i;
        }

        for (auto& op : operations) {
            int oldVal = op[0];
            int newVal = op[1];

            int idx = mp[oldVal]; //find oldVal index
            nums[idx] = newVal; //nums mein newVal daal do at idx 
            mp[newVal] = idx; //update index of newVal in mp
        }

        return nums;
    }
};