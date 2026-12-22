class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);
        for (int i=0 ; i<s.length() ; i++) {
            freq[s[i] - 'a']++;
        }

        sort(freq.rbegin(), freq.rend());

        int count = 0;
        for (int i=k ; i<26 ; i++) {
            count += freq[i];
        }

        return count;
    }
};