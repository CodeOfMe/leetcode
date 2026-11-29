// 990. Satisfiability of Equality Equations
#include "common.h"
class Solution {
public:
    vector<char> parent;

    // 带路径压缩的并查集 find
    int find(int c) {
        if (parent[c - 'a'] != c) parent[c - 'a'] = find(parent[c - 'a']);
        return parent[c - 'a'];
    }

    bool equationsPossible(vector<string>& equations) {
        parent.resize(26);
        for (int i = 0; i < 26; i++) parent[i] = 'a' + i;
        // 先合并等号约束
        for (auto& eq : equations) if (eq[1] == '=') {
            int rx = find(eq[0]), ry = find(eq.back());
            parent[rx - 'a'] = ry;
        }
        // 再检查非等号约束
        for (auto& eq : equations) if (eq[1] == '!')
            if (find(eq[0]) == find(eq.back())) return false;
        return true;
    }
};
