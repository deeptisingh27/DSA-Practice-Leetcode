class Solution {
public:
    int gcd(int a, int b){ //O(log(min(n, m)))
        while(b != 0) {
            int rem = a % b;
            a = b;
            b = rem;
        }

        return a;
    }

    string gcdOfStrings(string str1, string str2) {
        //T.C. = O(n + m) , n,m are length of strings

        // Check if a common divisor string is possible
        if (str1 + str2 != str2 + str1) //O(n + m)
            return "";

        int len = gcd(str1.size(), str2.size());

        return str1.substr(0, len);
    }
};