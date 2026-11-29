// 1202. Smallest String With Swaps
#include "common.h"
class Solution {
    vector<int> p;
    int find(int x) { return x != p[x] ? p[x] = find(p[x]) : p[x]; } // 路径压缩
    void unite(int x, int y) { p[find(x)] = find(y); }
public:
    // 并查集按连通分量收集字符，排序后按位置取最小字符
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        p.resize(n);
        iota(p.begin(), p.end(), 0);
        for (auto& pr : pairs) unite(pr[0], pr[1]);

        unordered_map<int, vector<char>> m; // 连通分量 -> 字符
        for (int i = 0; i < n; i++) m[find(i)].push_back(s[i]);
        for (auto& [k, v] : m) sort(v.begin(), v.end()); // 升序

        string res(n, ' ');
        unordered_map<int, int> idx;
        for (int i = 0; i < n; i++) {
            int r = find(i);
            res[i] = m[r][idx[r]++];
        }
        return res;
    }
};
