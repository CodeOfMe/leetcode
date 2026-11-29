// 721. Accounts Merge
#include "common.h"
class Solution {
public:
    // 邻接表 + DFS：把同一账户里的邮箱连成边，连通分量即同一人。
    void explore(const string& mail,
                 unordered_map<string, vector<string>>& edges,
                 unordered_set<string>& visited,
                 vector<string>& q) {
        q.push_back(mail);
        visited.insert(mail);
        for (const string& v : edges[mail]) {
            if (!visited.count(v)) explore(v, edges, visited, q);
        }
    }

    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        unordered_map<string, vector<string>> edges;
        unordered_map<string, string> owner;
        unordered_set<string> visited;
        vector<vector<string>> res;

        for (auto& acc : accounts) {
            // 首个元素是名字，其余是邮箱；相邻不同邮箱之间连边
            owner[acc[1]] = acc[0];
            for (int i = 1; i + 1 < (int)acc.size(); i++) {
                if (acc[i] != acc[i + 1]) {
                    edges[acc[i]].push_back(acc[i + 1]);
                    edges[acc[i + 1]].push_back(acc[i]);
                }
            }
        }

        for (auto& acc : accounts) {
            if (!visited.count(acc[1])) {
                vector<string> q;
                explore(acc[1], edges, visited, q);
                sort(q.begin(), q.end());
                vector<string> row;
                row.push_back(acc[0]);
                for (auto& m : q) row.push_back(m);
                res.push_back(row);
            }
        }
        return res;
    }
};
