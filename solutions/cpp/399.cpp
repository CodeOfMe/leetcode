// 399. Evaluate Division
#include "common.h"

// 把变量看作节点、比值看作有向边，构图后从每个未访问变量出发做 DFS，
// 记录任意可达变量对的比值。忠实移植 Python 里 explore 的递归思路。
class Solution {
    unordered_map<string, unordered_set<string>> edges;   // 邻接表（边集合）
    unordered_map<string, double> vals;                   // 比值字典，key = a + "\x01" + b
    unordered_map<string, double> results;                // 结果字典，key = x + "\x01" + y
    unordered_set<string> visited;                        // 已访问的节点集合

    static string key(const string& a, const string& b) { return a + "\x01" + b; }

    // 递归查找两变量之间的比值关系。r 为当前路径乘积，q 为当前路径节点集合避免重复。
    void explore(const string& x, const string& y, double r, unordered_set<string> q) {
        results[key(x, y)] = r;
        for (const string& z : edges[y]) {
            if (!q.count(z)) {
                double rr = r * vals[key(y, z)];
                results[key(x, z)] = rr;
                results[key(z, x)] = 1.0 / rr;
                q.insert(z);
                explore(x, z, rr, q);
                q.erase(z);
            }
        }
    }

public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values,
                                vector<vector<string>>& queries) {
        // 构建图结构与比值字典
        for (size_t i = 0; i < equations.size(); i++) {
            const string& a = equations[i][0];
            const string& b = equations[i][1];
            edges[a].insert(b);
            edges[b].insert(a);
            vals[key(a, b)] = values[i];
            vals[key(b, a)] = 1.0 / values[i];
        }

        // 遍历每个方程中的变量，对未访问者发起一次 explore
        for (auto& eq : equations) {
            for (auto& p : eq) {
                if (!visited.count(p)) {
                    visited.insert(p);
                    explore(p, p, 1.0, {p});
                }
            }
        }

        // 查询处理：不存在则返回 -1.0
        vector<double> res;
        for (auto& q : queries) {
            string k = key(q[0], q[1]);
            res.push_back(results.count(k) ? results[k] : -1.0);
        }
        return res;
    }
};
