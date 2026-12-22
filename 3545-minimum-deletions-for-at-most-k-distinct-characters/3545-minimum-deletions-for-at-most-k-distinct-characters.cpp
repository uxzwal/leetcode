#include <vector>
#include <string>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        // Step 1: Count frequency of each character
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }
        
        // Step 2: Collect non-zero frequencies
        vector<int> counts;
        for (int f : freq) {
            if (f > 0) {
                counts.push_back(f);
            }
        }
        
        // If distinct characters are already <= k, return 0
        int distinct = counts.size();
        if (distinct <= k) {
            return 0;
        }
        
        // Step 3: Sort frequencies in ascending order
        sort(counts.begin(), counts.end());
        
        // Step 4: Sum the smallest (distinct - k) frequencies
        int deletions = 0;
        int toRemove = distinct - k;
        for (int i = 0; i < toRemove; i++) {
            deletions += counts[i];
        }
        
        return deletions;
    }
};
