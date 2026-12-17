
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> L(n, 2), R(n, 2);

        L[0] = 1;
        R[n - 1] = 1;

        // Longest arithmetic subarray ending at i
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                L[i] = L[i - 1] + 1;
            }
        }

        // Longest arithmetic subarray starting at i
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                R[i] = R[i + 1] + 1;
            }
        }

        int ans = max(L[n - 2], R[1]) + 1;

        // Try replacing each middle element
        for (int i = 1; i < n - 1; i++) {

            int diff = nums[i + 1] - nums[i - 1];

            // Best length by extending either side
            int cur = max(L[i - 1], R[i + 1]) + 1;

            // Can we connect both sides?
            if (diff % 2 == 0) {
                int d = diff / 2;

                int left = 1;
                int right = 1;

                if (i >= 2 &&
                    nums[i - 1] - nums[i - 2] == d) {
                    left = L[i - 1];
                }

                if (i + 2 < n &&
                    nums[i + 2] - nums[i + 1] == d) {
                    right = R[i + 1];
                }

                cur = max(cur, left + right + 1);
            }

            ans = max(ans, cur);
        }

        return ans;
    }
};
