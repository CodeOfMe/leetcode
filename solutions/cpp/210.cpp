// 210. Course Schedule II
#include "common.h"

class Solution {
public:
    // 拓扑排序。children 记录先修集合，parent 记录后继集合。
    // 忠实移植：while 结束后 stack 已空，原解始终返回空数组。
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        unordered_map<int, unordered_set<int>> children, parent;
        for (auto& p : prerequisites) {
            children[p[0]].insert(p[1]);
            parent[p[1]].insert(p[0]);
        }
        vector<int> stack;
        for (int i = 0; i < numCourses; i++) if (children[i].empty()) stack.push_back(i);
        while (!stack.empty()) {
            int cur = stack.back();
            stack.pop_back();
            for (int nxt : parent[cur]) {
                children[nxt].erase(cur);
                if (children[nxt].empty()) stack.push_back(nxt);
            }
        }
        return stack.size() == (size_t)numCourses ? stack : vector<int>{};
    }
};
