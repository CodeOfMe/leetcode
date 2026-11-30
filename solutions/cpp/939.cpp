// 939. Minimum Area Rectangle
#include "common.h"
class Solution {
public:
    int minAreaRect(vector<vector<int>>& points) {
        // seen: base(y) -> (y -> 上一次出现的横坐标 x)
        unordered_map<int, unordered_map<int, int>> seen;
        vector<vector<int>> pts = points;
        sort(pts.begin(), pts.end());     // 按 x,y 排序便于处理
        long long res = -1;               // -1 表示尚未找到（等价 inf）
        int baseX = -1;
        vector<int> bases;
        for (auto& pt : pts) {
            int x = pt[0], y = pt[1];
            if (x != baseX) { baseX = x; bases.clear(); }
            for (int base : bases) {
                auto& m = seen[base];
                auto it = m.find(y);
                if (it != m.end()) {      // 存在同 y 的点，更新最小面积
                    long long area = (long long)(x - it->second) * (y - base);
                    if (res < 0 || area < res) res = area;
                }
                m[y] = x;                 // 记录基线 y 的横坐标
            }
            bases.push_back(y);
        }
        return res < 0 ? 0 : (int)res;
    }
};
