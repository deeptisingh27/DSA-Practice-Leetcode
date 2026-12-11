class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        //brute force + 2 pointer : gives TLE

        /*
        int n1 = s.size();
        int n2 = t.size();
        if(n1 > n2) return false;

        // Har index 'skip' ko ek-ek karke replace karke dekho
        for (int skip = 0; skip < n1; skip++) {
            int i = 0, j = 0;

            while(i<n1 && j<n2){
                if(i == skip || s[i] == t[j]){
                    i++;
                    j++;
                }
                else{
                    j++;
                }
            }

            //if poora 's' match ho gaya
            if (i == n1) return true;
        }

        return false;
        */


        int n1 = s.size(), n2 = t.size();
        if (n1 > n2) return false;

        // Left se match karo: L[i] batayega s[0..i] t mein kahan tak match hua
        vector<int> L(n1, n2);
        int j = 0;
        for (int i = 0; i < n1; i++) {
            while (j < n2 && s[i] != t[j]) j++;
            if (j < n2) L[i] = j++;
        }

        // Right se match karo: R[i] batayega s[i..n1-1] t mein kahan se shuru hua
        vector<int> R(n1, -1);
        j = n2 - 1;
        for (int i = n1 - 1; i >= 0; i--) {
            while (j >= 0 && s[i] != t[j]) j--;
            if (j >= 0) R[i] = j--;
        }

        // skip wala loop O(1) mein check karega
        for (int skip = 0; skip < n1; skip++) {
            int left = (skip == 0) ? -1 : L[skip - 1];
            int right = (skip == n1 - 1) ? n2 : R[skip + 1];

            if (left + 1 < right) return true;
        }

        return false;
    }
};