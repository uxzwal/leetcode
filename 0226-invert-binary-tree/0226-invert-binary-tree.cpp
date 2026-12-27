class Solution {
public:
    int calculate(string s) {
        long result = 0;
        long lastNum = 0;
        long currNum = 0;
        char op = '+';
        int n = s.length();

        for (int i = 0; i < n; ++i) {
            char c = s[i];
            if (isdigit(c)) {
                currNum = currNum * 10 + (c - '0');
            }
            if ((!isdigit(c) && !isspace(c)) || i == n - 1) {
                if (op == '+') {
                    result += lastNum;
                    lastNum = currNum;
                } else if (op == '-') {
                    result += lastNum;
                    lastNum = -currNum;
                } else if (op == '*') {
                    lastNum *= currNum;
                } else if (op == '/') {
                    lastNum /= currNum;
                }
                op = c;
                currNum = 0;
            }
        }

        result += lastNum;
        return result;
    }
};
