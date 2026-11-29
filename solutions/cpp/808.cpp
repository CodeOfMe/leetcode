// 808. Soup Servings
#include "common.h"
#include <cmath>
class Solution {
public:
    // 记忆化 DFS 求概率：四种倒汤情况等概率。N 较大时结果趋近 1。
    map<pair<int,int>, double> visited;

    double dfs(int a, int b) {
        auto key = make_pair(a, b);
        auto it = visited.find(key);
        if (it != visited.end()) return it->second;
        double v;
        if (a <= 0 || b <= 0) {
            if (a < b) v = 1.0;
            else if (a == b) v = 0.5;
            else v = 0.0;
        } else {
            v = 0.25 * (dfs(a - 100, b) + dfs(a - 75, b - 25) + dfs(a - 50, b - 50) + dfs(a - 25, b - 75));
        }
        visited[key] = v;
        return v;
    }

    double soupServings(int n) {
        if (n > 4800) return 1.0;
        visited.clear();
        double ans = dfs(n, n);
        // 四舍五入到 5 位小数（模仿 Python round(x,5)）
        return floor(ans * 100000.0 + 0.5) / 100000.0;
    }
};
