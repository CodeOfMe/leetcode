// 839. Similar String Groups
#include "common.h"
class Solution {
public:
    int numSimilarGroups(vector<string>& A) {
        // 去重，得到唯一节点集合
        unordered_set<string> strs(A.begin(), A.end());
        vector<string> uniq(strs.begin(), strs.end());
        int n = (int)uniq.size();
        int L = (int)A[0].size();
        unordered_map<string, vector<string>> edges;
        for (auto& s : uniq) edges[s];
        if ((int)A.size() >= 2 * L) {
            // 分支一：枚举交换两个字符的变体
            for (auto& s : uniq) {
                for (int i = 0; i < L - 1; i++)
                    for (int j = i + 1; j < L; j++) {
                        string t = s;
                        swap(t[i], t[j]);
                        if (strs.count(t)) { edges[s].push_back(t); edges[t].push_back(s); }
                    }
            }
        } else {
            // 分支二：两两比较，相同字符数 == len-2 视为相似
            for (int a = 0; a < n; a++)
                for (int b = a + 1; b < n; b++) {
                    int same = 0;
                    for (int i = 0; i < L; i++) if (uniq[a][i] == uniq[b][i]) same++;
                    if (same == L - 2) { edges[uniq[a]].push_back(uniq[b]); edges[uniq[b]].push_back(uniq[a]); }
                }
        }
        unordered_set<string> visited;
        int res = 0;
        for (auto& s : uniq) {
            if (visited.count(s)) continue;
            res++;
            stack<string> st; st.push(s); visited.insert(s);
            while (!st.empty()) {
                string cur = st.top(); st.pop();
                for (auto& v : edges[cur]) if (!visited.count(v)) { visited.insert(v); st.push(v); }
            }
        }
        return res;
    }
};
