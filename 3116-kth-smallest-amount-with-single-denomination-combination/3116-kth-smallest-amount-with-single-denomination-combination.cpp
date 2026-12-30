class Solution {
public:
    long long findKthSmallest(vector<int>& coins, int k) {
        sort(coins.begin(), coins.end());
        vector<int> filtered;
        for (int c : coins) {
            bool redundant = false;
            for (int f : filtered) {
                if (c % f == 0) {
                    redundant = true;
                    break;
                }
            }
            if (!redundant) {
                filtered.push_back(c);
            }
        }
        int n = filtered.size();
        vector<long long> lcms(1 << n, 1);
        for (int mask = 1; mask < (1 << n); ++mask) {
            int bit = __builtin_ctz(mask);
            lcms[mask] = lcm(lcms[mask ^ (1 << bit)], (long long)filtered[bit]);
        }
        auto count = [&](long long x) {
            long long total = 0;
            for (int mask = 1; mask < (1 << n); ++mask) {
                long long terms = x / lcms[mask];
                if (__builtin_popcount(mask) & 1) {
                    total += terms;
                } else {
                    total -= terms;
                }
            }
            return total;
        };
        long long lo = 1, hi = (long long)filtered[0] * k;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (count(mid) >= k) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }
};
