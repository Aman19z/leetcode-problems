
class Solution {
    static constexpr int MOD = 1'000'000'007;

public:
    int findGoodStrings(int n, string s1, string s2, string evil) {
        int m = evil.size();

        // Build KMP LPS array.
        vector<int> lps(m, 0);

        for (int i = 1, j = 0; i < m; i++) {
            while (j > 0 && evil[i] != evil[j]) {
                j = lps[j - 1];
            }

            if (evil[i] == evil[j]) {
                j++;
            }

            lps[i] = j;
        }

        // Precompute KMP transitions.
        vector<vector<int>> nxt(m, vector<int>(26, 0));

        for (int j = 0; j < m; j++) {
            for (int c = 0; c < 26; c++) {
                char ch = 'a' + c;
                int k = j;

                while (k > 0 && evil[k] != ch) {
                    k = lps[k - 1];
                }

                if (evil[k] == ch) {
                    k++;
                }

                nxt[j][c] = k;
            }
        }

        // dp[pos][matched][tightLow][tightHigh]
        vector<vector<vector<vector<int>>>> dp(
            n + 1,
            vector<vector<vector<int>>>(
                m, vector<vector<int>>(2, vector<int>(2, 0))
            )
        );

        dp[0][0][1][1] = 1;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int low = 0; low < 2; low++) {
                    for (int high = 0; high < 2; high++) {
                        int ways = dp[i][j][low][high];

                        if (ways == 0) continue;

                        int start = low ? s1[i] - 'a' : 0;
                        int end = high ? s2[i] - 'a' : 25;

                        for (int c = start; c <= end; c++) {
                            int nj = nxt[j][c];

                            // Reject strings containing evil.
                            if (nj == m) continue;

                            int nl = low && (c == s1[i] - 'a');
                            int nh = high && (c == s2[i] - 'a');

                            int& val = dp[i + 1][nj][nl][nh];

                            val = (val + ways) % MOD;
                        }
                    }
                }
            }
        }

        // Sum all valid states after constructing n characters.
        int ans = 0;

        for (int j = 0; j < m; j++) {
            for (int low = 0; low < 2; low++) {
                for (int high = 0; high < 2; high++) {
                    ans = (ans + dp[n][j][low][high]) % MOD;
                }
            }
        }

        return ans;
    }
};
