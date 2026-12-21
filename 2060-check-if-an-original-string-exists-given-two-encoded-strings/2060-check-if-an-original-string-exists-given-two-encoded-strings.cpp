class Solution {
    // memo[i][j][diff + 1000]: -1 = unvisited, 0 = false, 1 = true
    int memo[41][41][2001];

    bool dfs(int i, int j, int diff, const string& s1, const string& s2) {
        // Base case: both strings fully traversed
        if (i == s1.size() && j == s2.size()) {
            return diff == 0;
        }

        if (memo[i][j][diff + 1000] != -1) {
            return memo[i][j][diff + 1000];
        }

        // Case 1: s1[i] is a digit -> try all possible splits (1 to 3 digits)
        if (i < s1.size() && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < s1.size() && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + val, s1, s2)) {
                    return memo[i][j][diff + 1000] = 1;
                }
            }
            return memo[i][j][diff + 1000] = 0;
        }

        // Case 2: s2[j] is a digit -> try all possible splits (1 to 3 digits)
        if (j < s2.size() && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < s2.size() && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - val, s1, s2)) {
                    return memo[i][j][diff + 1000] = 1;
                }
            }
            return memo[i][j][diff + 1000] = 0;
        }

        // Case 3: Both pointers are at letters (or end of string)
        if (diff > 0) {
            // s1 has extra wildcard length; consume one character from s2
            if (j < s2.size() && dfs(i, j + 1, diff - 1, s1, s2)) {
                return memo[i][j][diff + 1000] = 1;
            }
        } else if (diff < 0) {
            // s2 has extra wildcard length; consume one character from s1
            if (i < s1.size() && dfs(i + 1, j, diff + 1, s1, s2)) {
                return memo[i][j][diff + 1000] = 1;
            }
        } else {
            // diff == 0: characters must match directly
            if (i < s1.size() && j < s2.size() && s1[i] == s2[j]) {
                if (dfs(i + 1, j + 1, 0, s1, s2)) {
                    return memo[i][j][diff + 1000] = 1;
                }
            }
        }

        return memo[i][j][diff + 1000] = 0;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        memset(memo, -1, sizeof(memo));
        return dfs(0, 0, 0, s1, s2);
    }
};
