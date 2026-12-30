class Solution {
public:
    vector<int> validSequence(string word1, string word2) {
        int n = word1.size(), m = word2.size();
        vector<int> rem(n + 1, m);
        for (int i = n - 1; i >= 0; --i) {
            rem[i] = rem[i + 1];
            if (rem[i] > 0 && word1[i] == word2[rem[i] - 1]) {
                --rem[i];
            }
        }
        vector<int> ans;
        bool skipped = false;
        for (int i = 0, j = 0; i < n && j < m; ++i) {
            if (word1[i] == word2[j]) {
                ans.push_back(i);
                ++j;
            } else if (!skipped && rem[i + 1] <= j + 1) {
                ans.push_back(i);
                ++j;
                skipped = true;
            }
        }
        return ans.size() == m ? ans : vector<int>{};
    }
};

