class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        int n = nums.size();
        // dp[j] stores the max score difference for subarray nums[i...j]
        vector<int> dp = nums; 
        
        // Iterate backwards for the left endpoint i
        for (int i = n - 2; i >= 0; --i) {
            // Iterate forwards for the right endpoint j
            for (int j = i + 1; j < n; ++j) {
                dp[j] = max(nums[i] - dp[j], nums[j] - dp[j - 1]);
            }
        }
        
        // Player 1 wins or ties if score difference >= 0
        return dp[n - 1] >= 0;
    }
};
