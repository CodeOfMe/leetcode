// 310. Minimum Height Trees
#include "common.h"

class Solution {
public:
    // Topological leaf-peeling: iteratively strip leaves, the last one or two remaining nodes are the optimal roots
    vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
        if (n == 1) return {0};

        // Build the adjacency table (using a set makes it convenient to remove neighbor nodes)
        vector<unordered_set<int>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].insert(e[1]);
            adj[e[1]].insert(e[0]);
        }

        // Find all leaf nodes (degree is 1)
        vector<int> leaves;
        for (int i = 0; i < n; i++) if ((int)adj[i].size() == 1) leaves.push_back(i);

        while (n > 2) {
            n -= (int)leaves.size();          // Update the node count
            vector<int> newleaves;
            for (int i : leaves) {
                int j = *adj[i].begin();      // A leaf has only one neighbor node
                adj[i].erase(j);
                adj[j].erase(i);
                if ((int)adj[j].size() == 1) newleaves.push_back(j);
            }
            leaves = newleaves;
        }
        return leaves;
    }
};
