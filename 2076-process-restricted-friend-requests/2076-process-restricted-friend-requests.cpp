class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        vector<int> parent(n);
        iota(parent.begin(), parent.end(), 0);
        
        auto find = [&](auto& self, int x) -> int {
            if (parent[x] == x) return x;
            return parent[x] = self(self, parent[x]);
        };
        
        vector<bool> ans;
        ans.reserve(requests.size());
        
        for (const auto& req : requests) {
            int u = find(find, req[0]);
            int v = find(find, req[1]);
            
            if (u == v) {
                ans.push_back(true);
                continue;
            }
            
            bool ok = true;
            for (const auto& res : restrictions) {
                int x = find(find, res[0]);
                int y = find(find, res[1]);
                if ((x == u && y == v) || (x == v && y == u)) {
                    ok = false;
                    break;
                }
            }
            
            if (ok) {
                parent[u] = v;
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }
        
        return ans;
    }
};