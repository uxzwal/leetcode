class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        // Compare the first node of the first edge with both nodes of the second edge
        if (edges[0][0] == edges[1][0] || edges[0][0] == edges[1][1]) {
            return edges[0][0];
        }
        
        // If edges[0][0] isn't the common node, edges[0][1] must be
        return edges[0][1];
    }
};
