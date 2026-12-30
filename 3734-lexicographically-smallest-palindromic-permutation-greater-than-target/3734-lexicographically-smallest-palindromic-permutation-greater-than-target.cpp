class Solution {
public:
    string lexPalindromicPermutation(string s, string target) {
        int n = s.size();
        int freq[26] = {};
        for (char c : s) {
            ++freq[c - 'a'];
        }
        int odd = 0;
        string mid = "";
        for (int c = 0; c < 26; ++c) {
            if (freq[c] % 2 == 1) {
                ++odd;
                mid = string(1, 'a' + c);
            }
        }
        if (odd > 1) {
            return "";
        }
        int half[26] = {};
        for (int c = 0; c < 26; ++c) {
            half[c] = freq[c] / 2;
        }
        auto build = [&](const string& left) {
            string right = left;
            reverse(right.begin(), right.end());
            return left + mid + right;
        };
        int h = n / 2;
        int rem[26];
        copy(begin(half), end(half), begin(rem));
        bool exact = true;
        for (int i = 0; i < h; ++i) {
            int t = target[i] - 'a';
            if (rem[t] == 0) {
                exact = false;
                break;
            }
            --rem[t];
        }
        if (exact) {
            string cand = build(target.substr(0, h));
            if (cand > target) {
                return cand;
            }
        }
        copy(begin(half), end(half), begin(rem));
        int lastIdx = -1;
        char lastChar = 0;
        for (int i = 0; i < h; ++i) {
            int t = target[i] - 'a';
            for (int c = t + 1; c < 26; ++c) {
                if (rem[c] > 0) {
                    lastIdx = i;
                    lastChar = 'a' + c;
                    break;
                }
            }
            if (rem[t] > 0) {
                --rem[t];
            } else {
                break;
            }
        }
        if (lastIdx == -1) {
            return "";
        }
        copy(begin(half), end(half), begin(rem));
        string left = "";
        for (int i = 0; i < lastIdx; ++i) {
            left += target[i];
            --rem[target[i] - 'a'];
        }
        left += lastChar;
        --rem[lastChar - 'a'];
        for (int c = 0; c < 26; ++c) {
            left.append(rem[c], 'a' + c);
        }
        return build(left);
    }
};
