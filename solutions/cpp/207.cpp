// 207. Course Schedule
#include "common.h"

class Solution {
public:
    // 三色 DFS 检测环：-1 未访问，0 正在访问，1 已完全访问。
    bool cycle(int course, vector<vector<int>>& route, vector<int>& visited) {
        visited[course] = 0;
        for (int nxt : route[course]) {
            if (visited[nxt] == 0 || (visited[nxt] == -1 && cycle(nxt, route, visited)))
                return true;
        }
        visited[course] = 1;
        return false;
    }

    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<vector<int>> route(numCourses);
        for (auto& p : prerequisites) route[p[1]].push_back(p[0]);
        vector<int> visited(numCourses, -1);
        for (int i = 0; i < numCourses; i++)
            if (visited[i] == -1 && cycle(i, route, visited)) return false;
        return true;
    }
};
