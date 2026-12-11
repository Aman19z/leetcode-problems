
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        if (n > m) return false;

        int i = 0; // Matched characters without replacement
        int j = 0; // Matched characters with at most one replacement

        for (char c : t) {
            // Match using the replacement if needed.
            if (j < n && s[j] == c) {
                j++;
            }

            // Ensure the replacement state can skip one
            // character from s when necessary.
            if (j < i + 1) {
                j = i + 1;
            }

            // Match without using replacement.
            if (i < n && s[i] == c) {
                i++;
            }

            if (j == n) return true;
        }

        return j == n;
    }
};
