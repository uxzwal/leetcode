class Solution {
public:
    vector<int> findMissingElements(vector<int>& nums) {
        auto [minIt, maxIt] = minmax_element(nums.begin(), nums.end());
        unordered_set<int> present(nums.begin(), nums.end());
        
        vector<int> missing;
        for (int x = *minIt + 1; x < *maxIt; ++x) {
            if (!present.count(x)) {
                missing.push_back(x);
            }
        }
        return missing;
    }
};
