class Solution {
public:
    // memo[i][j][diff + 1000]:
    // -1 = unvisited, 0 = false, 1 = true
    int memo[41][41][2005];

    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        int n1 = s1.size(), n2 = s2.size();

        // Base case: both strings reached the end
        if (i == n1 && j == n2) {
            return diff == 0;
        }

        // Check memoization table
        int& res = memo[i][j][diff + 1000];
        if (res != -1) {
            return res;
        }

        // Case 1: s1[i] is a digit -> expand possible numbers (1 to 3 consecutive digits)
        if (i < n1 && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + val)) {
                    return res = 1;
                }
            }
            return res = 0;
        }

        // Case 2: s2[j] is a digit -> expand possible numbers (1 to 3 consecutive digits)
        if (j < n2 && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - val)) {
                    return res = 1;
                }
            }
            return res = 0;
        }

        // Case 3: Neither is a digit (or one string is finished)
        // If diff == 0, both must have matching letters
        if (diff == 0) {
            if (i < n1 && j < n2 && s1[i] == s2[j]) {
                return res = dfs(s1, s2, i + 1, j + 1, 0);
            }
            return res = 0;
        }
        // If diff > 0, s1 is ahead; consume a letter from s2
        else if (diff > 0) {
            if (j < n2) {
                return res = dfs(s1, s2, i, j + 1, diff - 1);
            }
            return res = 0;
        }
        // If diff < 0, s2 is ahead; consume a letter from s1
        else {
            if (i < n1) {
                return res = dfs(s1, s2, i + 1, j, diff + 1);
            }
            return res = 0;
        }
    }

    bool possiblyEquals(string s1, string s2) {
        memset(memo, -1, sizeof(memo));
        return dfs(s1, s2, 0, 0, 0);
    }
};