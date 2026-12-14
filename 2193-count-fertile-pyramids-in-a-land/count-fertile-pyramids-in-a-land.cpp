
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> dp(m, vector<int>(n, 0));
        int ans = 0;

        // Count normal pyramids
        for (int i = m - 1; i >= 0; i--) {
            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 0) {
                    dp[i][j] = -1;
                }
                else if (i == m - 1 || j == 0 || j == n - 1) {
                    dp[i][j] = 0;
                }
                else {
                    dp[i][j] = 1 + min({
                        dp[i + 1][j - 1],
                        dp[i + 1][j],
                        dp[i + 1][j + 1]
                    });

                    ans += dp[i][j];
                }
            }
        }

        // Count inverse pyramids
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (grid[i][j] == 0) {
                    dp[i][j] = -1;
                }
                else if (i == 0 || j == 0 || j == n - 1) {
                    dp[i][j] = 0;
                }
                else {
                    dp[i][j] = 1 + min({
                        dp[i - 1][j - 1],
                        dp[i - 1][j],
                        dp[i - 1][j + 1]
                    });

                    ans += dp[i][j];
                }
            }
        }

        return ans;
    }
};
