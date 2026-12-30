class Solution {
public:
    int minimumDeletions(vector<int>& nums) {
        int n = nums.size();
        int minIdx = 0, maxIdx = 0;
        for (int i = 1; i < n; ++i) {
            if (nums[i] < nums[minIdx]) minIdx = i;
            if (nums[i] > nums[maxIdx]) maxIdx = i;
        }
        if (minIdx > maxIdx) swap(minIdx, maxIdx);
        return min({maxIdx + 1, n - minIdx, (minIdx + 1) + (n - maxIdx)});
    }
};
