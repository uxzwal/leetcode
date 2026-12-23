#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    long long appealSum(string s) {
        long long total_appeal = 0;
        long long n = s.length();
        
        // Stores the last seen index of each lowercase English letter ('a' - 'z')
        vector<int> last_pos(26, -1);
        
        for (int i = 0; i < n; ++i) {
            int char_idx = s[i] - 'a';
            
            // Number of valid left endpoints * number of valid right endpoints
            long long left_choices = i - last_pos[char_idx];
            long long right_choices = n - i;
            
            total_appeal += left_choices * right_choices;
            
            // Update the last seen position for this character
            last_pos[char_idx] = i;
        }
        
        return total_appeal;
    }
};
