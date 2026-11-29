// 1048. Longest String Chain
#include "common.h"

class Solution {
    // 构建长度差 1 的前驱图，DFS 求每个单词出发的最长链；用 memo 避免重复计算。
    unordered_map<string, vector<string>> graph;
    unordered_map<string, int> memo;

    int dfs(const string& w) {
        auto it = memo.find(w);
        if (it != memo.end()) return it->second;
        int best = 1;
        for (auto& w2 : graph[w]) best = max(best, 1 + dfs(w2));
        return memo[w] = best;
    }
public:
    int longestStrChain(vector<string>& words) {
        unordered_map<int, vector<string>> byLen;
        for (auto& w : words) byLen[w.size()].push_back(w);
        for (auto& w1 : words) {
            for (auto& w2 : byLen[w1.size() + 1]) {
                for (int i = 0; i < (int)w2.size(); i++) {
                    if (w2.substr(0, i) + w2.substr(i + 1) == w1)
                        graph[w1].push_back(w2);
                }
            }
        }
        int ans = 0;
        for (auto& w : words) ans = max(ans, dfs(w));
        return ans;
    }
};
