class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        //kaun kisme badal sakte hai
        unordered_map<char, unordered_set<char>> mp;
        for (auto m : mappings) {
            mp[m[0]].insert(m[1]);
        }

        //s ke har index 'i' se sub ko match karke dekho
        for (int i = 0; i <= s.size() - sub.size(); i++) {
            int j = 0;
            
            //Ya toh dono characters pehle se same hain (sub[j] == s[i + j]), OR
            //mp mein sub[j] ko s[i + j] banane ki permission hai
            while (j < sub.size() && (sub[j] == s[i + j] || mp[sub[j]].count(s[i + j]))) {
                j++;
            }
            
            // Agar j poora sub.size() tak pahunch gaya, matlab poora word match ho gaya!
            if (j == sub.size()) return true;
        }

        return false;
    }
};