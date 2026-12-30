#include <string>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

class Solution {
    // Greedily decomposes 'rem' into the fewest single digits (9 down to 2)
    // and returns them sorted in ascending order for the smallest number.
    string getMinDigits(long long rem) {
        string digits = "";
        for (int d = 9; d >= 2; --d) {
            while (rem % d == 0) {
                digits += to_string(d);
                rem /= d;
            }
        }
        reverse(digits.begin(), digits.end());
        return digits;
    }

public:
    string smallestNumber(string num, long long t) {
        // 1. Verify t only has prime factors 2, 3, 5, 7
        long long temp = t;
        for (int p : {2, 3, 5, 7}) {
            while (temp % p == 0) temp /= p;
        }
        if (temp > 1) return "-1";

        int n = num.size();
        vector<long long> rem(n + 1, t);
        int firstZero = n;

        // 2. Track remaining required product along the prefix
        for (int i = 0; i < n; ++i) {
            if (num[i] == '0') {
                firstZero = i;
                break;
            }
            int d = num[i] - '0';
            rem[i + 1] = rem[i] / gcd(rem[i], (long long)d);
        }

        // If no zeros exist and requirement is already met, return num
        if (firstZero == n && rem[n] == 1) {
            return num;
        }

        // 3. Try increasing a digit from right to left
        int startIdx = min(n - 1, firstZero);
        for (int i = startIdx; i >= 0; --i) {
            int currDigit = num[i] - '0';
            int spacesRight = n - 1 - i;

            for (int d = currDigit + 1; d <= 9; ++d) {
                long long remAfter = rem[i] / gcd(rem[i], (long long)d);
                string suffixDigits = getMinDigits(remAfter);

                if (suffixDigits.size() <= spacesRight) {
                    string res = num.substr(0, i);
                    res += to_string(d);
                    // Pad remaining spaces with '1's before the factored digits
                    res += string(spacesRight - suffixDigits.size(), '1');
                    res += suffixDigits;
                    return res;
                }
            }
        }

        // 4. If no same-length number works, build a longer number
        string minDigits = getMinDigits(t);
        int totalLen = max(n + 1, (int)minDigits.size());
        return string(totalLen - minDigits.size(), '1') + minDigits;
    }
};
