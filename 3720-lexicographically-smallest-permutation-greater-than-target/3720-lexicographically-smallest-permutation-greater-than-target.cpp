class Solution {
public:
    string lexGreaterPermutation(string s, string target) {
        int n = s.size();
        int cnt[26] = {};
        for (char c : s) {
            ++cnt[c - 'a'];
        }
        int lastValidIdx = -1;
        char lastValidChar = 0;
        for (int i = 0; i < n; ++i) {
            int t = target[i] - 'a';
            for (int c = t + 1; c < 26; ++c) {
                if (cnt[c] > 0) {
                    lastValidIdx = i;
                    lastValidChar = 'a' + c;
                    break;
                }
            }
            if (cnt[t] > 0) {
                --cnt[t];
            } else {
                break;
            }
        }
        if (lastValidIdx == -1) {
            return "";
        }
        fill(begin(cnt), end(cnt), 0);
        for (char c : s) {
            ++cnt[c - 'a'];
        }
        string ans = "";
        for (int i = 0; i < lastValidIdx; ++i) {
            ans += target[i];
            --cnt[target[i] - 'a'];
        }
        ans += lastValidChar;
        --cnt[lastValidChar - 'a'];
        for (int c = 0; c < 26; ++c) {
            ans.append(cnt[c], 'a' + c);
        }
        return ans;
    }
};
