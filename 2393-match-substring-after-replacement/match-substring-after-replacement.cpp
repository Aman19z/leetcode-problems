
class Solution {
public:
    bool matchReplacement(string s, string sub,
                          vector<vector<char>>& mappings) {
        
        bool canReplace[128][128] = {};

        // Store allowed replacements.
        for (const auto& p : mappings) {
            canReplace[(unsigned char)p[0]]
                      [(unsigned char)p[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        // Try every possible starting position.
        for (int i = 0; i <= n - m; i++) {
            bool valid = true;

            for (int j = 0; j < m; j++) {
                char original = sub[j];
                char target = s[i + j];

                // Exact match or valid directional replacement.
                if (original != target &&
                    !canReplace[(unsigned char)original]
                               [(unsigned char)target]) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                return true;
            }
        }

        return false;
    }
};
