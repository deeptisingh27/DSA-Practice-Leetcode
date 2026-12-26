class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {

        map<int, int> freq;
        for(int bulb : bulbs){
            freq[bulb]++;
        }
        
        vector<int> ans;
        for(auto it : freq){
            if(it.second % 2 != 0)
                ans.push_back(it.first);
        }

        return ans;
    }
};