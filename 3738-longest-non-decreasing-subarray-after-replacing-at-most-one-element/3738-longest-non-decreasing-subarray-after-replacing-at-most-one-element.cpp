class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2) return n;

        vector<int> left(n, 1), right(n, 1);

        // Longest non-decreasing subarray ending at i
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Longest non-decreasing subarray starting at i
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 1;
        for (int i = 0; i < n; ++i) {
            ans = max(ans, left[i]);
            
            // Replace nums[i] to extend the left subarray
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }
            // Replace nums[i] to extend the right subarray
            if (i < n - 1) {
                ans = max(ans, right[i + 1] + 1);
            }
            // Replace nums[i] to merge left and right subarrays
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, left[i - 1] + 1 + right[i + 1]);
            }
        }

        return ans;
    }
};
