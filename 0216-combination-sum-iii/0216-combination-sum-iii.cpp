#include <vector>

using namespace std;

class Solution {
private:
    void backtrack(int start, int k, int target, vector<int>& path, vector<vector<int>>& result) {
        // Base case: found a valid combination of size k summing to n
        if (path.size() == k && target == 0) {
            result.push_back(path);
            return;
        }
        
        // Pruning: stop if we've picked k numbers or exceeded the target sum
        if (path.size() == k || target < 0) {
            return;
        }
        
        for (int i = start; i <= 9; ++i) {
            // Since i increases, if i > target, no further numbers can work
            if (i > target) break;
            
            path.push_back(i);                              // Choose
            backtrack(i + 1, k, target - i, path, result);  // Explore
            path.pop_back();                                // Un-choose (Backtrack)
        }
    }

public:
    vector<vector<int>> combinationSum3(int k, int n) {
        vector<vector<int>> result;
        vector<int> path;
        backtrack(1, k, n, path, result);
        return result;
    }
};
