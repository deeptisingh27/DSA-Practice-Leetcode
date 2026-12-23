class Solution {
public:
    long long appealSum(string s) {
        long long totalAppeal = 0;
        int n = s.length();
        // Stores the most recent index of each character 'a'-'z'
        vector<int> lastPos(26, -1);
        
        for (int i = 0; i < n; ++i) {
            int charIdx = s[i] - 'a';
            
            // Substrings starting after the previous occurrence of s[i] and ending at or after i
            long long leftChoices = i - lastPos[charIdx];
            long long rightChoices = n - i;
            
            totalAppeal += leftChoices * rightChoices;
            
            // Update the last seen position for this character
            lastPos[charIdx] = i;
        }
        
        return totalAppeal;
    }
};