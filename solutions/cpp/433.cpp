// 433. Minimum Genetic Mutation
#include "common.h"

class Solution {
public:
    // 广度优先逐层扩展：每层尝试替换单个字符，命中基因库后移除避免重复访问
    int minMutation(string start, string end, vector<string>& bank) {
        unordered_set<string> genes(bank.begin(), bank.end());
        vector<string> bfs = {start};
        int cnt = 0;
        while (!bfs.empty()) {
            vector<string> arr;
            for (string& g : bfs) {
                if (g == end) return cnt;
                for (int i = 0; i < (int)g.size(); i++) {
                    char orig = g[i];
                    for (char c : {'A', 'G', 'T', 'C'}) {
                        if (c == orig) continue;
                        g[i] = c;
                        if (genes.count(g)) {
                            arr.push_back(g);
                            genes.erase(g);
                        }
                    }
                    g[i] = orig;
                }
            }
            bfs = arr;
            cnt++;
        }
        return -1;
    }
};
