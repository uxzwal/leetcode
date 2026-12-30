class Solution {
public:
    bool sumGame(string num) {
        int n = num.size();
        int diff = 0, qDiff = 0;
        for (int i = 0; i < n / 2; ++i) {
            if (num[i] == '?') {
                --qDiff;
            } else {
                diff += num[i] - '0';
            }
        }
        for (int i = n / 2; i < n; ++i) {
            if (num[i] == '?') {
                ++qDiff;
            } else {
                diff -= num[i] - '0';
            }
        }
        return diff * 2 != qDiff * 9;
    }
};
