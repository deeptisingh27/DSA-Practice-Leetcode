class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int total = 0;

        // Helper lambda to count upright pyramids on a given matrix
        auto countUpright = [&](vector<vector<int>> dp) {
            int count = 0;
            // Traverse bottom-up from the second-to-last row
            for (int r = m - 2; r >= 0; --r) {
                for (int c = 1; c < n - 1; ++c) {
                    if (dp[r][c] == 1) {
                        dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                        count += dp[r][c] - 1;
                    }
                }
            }
            return count;
        };

        // 1. Count regular pyramids
        total += countUpright(grid);

        // 2. Flip grid vertically and count inverse pyramids
        reverse(grid.begin(), grid.end());
        total += countUpright(grid);

        return total;
    }
};