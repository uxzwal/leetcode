class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int left = 0; // Points to the position where the next non-zero should go
        
        for (int right = 0; right < nums.size(); right++) {
            if (nums[right] != 0) {
                // Only swap if pointers are at different positions to avoid redundant self-swaps
                if (left != right) {
                    swap(nums[left], nums[right]);
                }
                left++;
            }
        }
    }
};
