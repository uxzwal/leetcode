class Solution {
public:
    int maxCollectedFruits(vector<vector<int>>& fruits) {
        int n = fruits.size();
        int total = 0;

        // 1. Child 1 collects the entire main diagonal
        for (int i = 0; i < n; ++i) {
            total += fruits[i][i];
        }

        // 2. Child 2 (Top-Right region: i < j)
        vector<vector<int>> dp2(n, vector<int>(n, -1));
        dp2[0][n - 1] = fruits[0][n - 1];
        for (int i = 1; i < n - 1; ++i) {
            for (int j = max(i + 1, n - 1 - i); j < n; ++j) {
                int bestPrev = dp2[i - 1][j];
                if (j - 1 >= 0) bestPrev = max(bestPrev, dp2[i - 1][j - 1]);
                if (j + 1 < n)  bestPrev = max(bestPrev, dp2[i - 1][j + 1]);
                if (bestPrev != -1) {
                    dp2[i][j] = fruits[i][j] + bestPrev;
                }
            }
        }
        total += dp2[n - 2][n - 1];

        // 3. Child 3 (Bottom-Left region: i > j)
        vector<vector<int>> dp3(n, vector<int>(n, -1));
        dp3[n - 1][0] = fruits[n - 1][0];
        for (int j = 1; j < n - 1; ++j) {
            for (int i = max(j + 1, n - 1 - j); i < n; ++i) {
                int bestPrev = dp3[i][j - 1];
                if (i - 1 >= 0) bestPrev = max(bestPrev, dp3[i - 1][j - 1]);
                if (i + 1 < n)  bestPrev = max(bestPrev, dp3[i + 1][j - 1]);
                if (bestPrev != -1) {
                    dp3[i][j] = fruits[i][j] + bestPrev;
                }
            }
        }
        total += dp3[n - 1][n - 2];

        return total;
    }
};
