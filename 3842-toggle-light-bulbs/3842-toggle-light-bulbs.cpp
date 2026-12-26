#include <vector>

using namespace std;

class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        // Bulbs are numbered 1 to 100; all start off (false)
        vector<bool> isOn(101, false);
        
        // Toggle each specified bulb
        for (int b : bulbs) {
            isOn[b] = !isOn[b];
        }
        
        // Collect all bulbs that remain on in ascending order
        vector<int> result;
        for (int i = 1; i <= 100; ++i) {
            if (isOn[i]) {
                result.push_back(i);
            }
        }
        
        return result;
    }
};
