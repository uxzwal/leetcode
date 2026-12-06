#include <vector>
#include <unordered_map>
#include <stack>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> inDeg, outDeg;

        adj.reserve(pairs.size());
        inDeg.reserve(pairs.size());
        outDeg.reserve(pairs.size());

        for (const auto& p : pairs) {
            int u = p[0], v = p[1];
            adj[u].push_back(v);
            outDeg[u]++;
            inDeg[v]++;
        }

        int startNode = pairs[0][0];
        for (const auto& [node, out] : outDeg) {
            if (out - inDeg[node] == 1) {
                startNode = node;
                break;
            }
        }

        vector<vector<int>> ans;
        ans.reserve(pairs.size());
        stack<int> st;
        st.push(startNode);

        while (!st.empty()) {
            int u = st.top();
            if (!adj[u].empty()) {
                int v = adj[u].back();
                adj[u].pop_back();
                st.push(v);
            } else {
                st.pop();
                if (!st.empty()) {
                    ans.push_back({st.top(), u});
                }
            }
        }

        reverse(ans.begin(), ans.end());
        return ans;
    }
};
