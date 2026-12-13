class Solution {
public:
    string replaceDigits(string s) {
        // Loop through all odd indices where the digits are located
        for (int i = 1; i < s.length(); i += 2) {
            // Shift the previous character (s[i - 1]) by the integer value of the digit (s[i] - '0')
            s[i] = s[i - 1] + (s[i] - '0');
        }
        return s;
    }
};
