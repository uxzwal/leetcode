#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> diff(n + 1, 0);
        
        // Step 1: Mark ranges of existing bulbs using a difference array
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int left = max(0, i - lights[i]);
                int right = min(n - 1, i + lights[i]);
                diff[left] += 1;
                diff[right + 1] -= 1;
            }
        }
        
        // Build the visibility status array
        vector<bool> isLit(n, false);
        int activeLights = 0;
        for (int i = 0; i < n; ++i) {
            activeLights += diff[i];
            if (activeLights > 0) {
                isLit[i] = true;
            }
        }
        
        // Step 2: Greedily cover remaining unlit positions
        int addedBulbs = 0;
        int i = 0;
        while (i < n) {
            if (isLit[i]) {
                i++;
            } else {
                // Place a bulb at i + 1 to cover i, i + 1, and i + 2
                addedBulbs++;
                i += 3;
            }
        }
        
        return addedBulbs;
    }
};
