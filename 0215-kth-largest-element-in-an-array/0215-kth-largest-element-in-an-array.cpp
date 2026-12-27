#include <vector>
#include <queue>
#include <functional>

using namespace std;

class Solution {
public:
    int findKthLargest(vector<int>& nums, int k) {
        // Min-heap to store the k largest elements
        priority_queue<int, vector<int>, greater<int>> minHeap;
        
        for (int num : nums) {
            minHeap.push(num);
            
            // Keep only the k largest elements in the heap
            if (minHeap.size() > k) {
                minHeap.pop();
            }
        }
        
        // The root of the min-heap is the kth largest element
        return minHeap.top();
    }
};
