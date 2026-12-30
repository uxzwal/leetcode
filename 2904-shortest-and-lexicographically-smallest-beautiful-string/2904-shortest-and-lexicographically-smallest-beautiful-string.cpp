class Solution {
public:
    string shortestBeautifulSubstring(string s, int k) {
        int n = s.size();
        int ones = 0;
        string ans = "";
        for (int l = 0, r = 0; r < n; ++r) {
            if (s[r] == '1') {
                ++ones;
            }
            while (ones > k) {
                if (s[l] == '1') {
                    --ones;
                }
                ++l;
            }
            if (ones == k) {
                while (l < r && s[l] == '0') {
                    ++l;
                }
                string sub = s.substr(l, r - l + 1);
                if (ans.empty() || sub.size() < ans.size() || (sub.size() == ans.size() && sub < ans)) {
                    ans = sub;
                }
            }
        }
        return ans;
    }
};
