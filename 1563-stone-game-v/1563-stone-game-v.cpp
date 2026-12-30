class Solution {
public:
    int stoneGameV(vector<int>& stoneValue) {
        int n = stoneValue.size();
        vector<int> pref(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            pref[i + 1] = pref[i] + stoneValue[i];
        }
        vector<vector<int>> dp(n, vector<int>(n, 0));
        vector<vector<int>> maxL(n, vector<int>(n, 0));
        vector<vector<int>> maxR(n, vector<int>(n, 0));
        for (int i = 0; i < n; ++i) {
            maxL[i][i] = stoneValue[i];
            maxR[i][i] = stoneValue[i];
        }
        for (int len = 2; len <= n; ++len) {
            int k = -1;
            for (int l = 0; l + len - 1 < n; ++l) {
                int r = l + len - 1;
                if (k < l) k = l;
                int total = pref[r + 1] - pref[l];
                while (k < r && (pref[k + 1] - pref[l]) * 2 < total) {
                    ++k;
                }
                int leftSum = pref[k + 1] - pref[l];
                if (leftSum * 2 == total) {
                    dp[l][r] = max(maxL[l][k], maxR[k + 1][r]);
                } else {
                    if (k > l) dp[l][r] = max(dp[l][r], maxL[l][k - 1]);
                    if (k < r) dp[l][r] = max(dp[l][r], maxR[k + 1][r]);
                }
                maxL[l][r] = max(maxL[l][r - 1], total + dp[l][r]);
                maxR[l][r] = max(maxR[l + 1][r], total + dp[l][r]);
            }
        }
        return dp[0][n - 1];
    }
};
