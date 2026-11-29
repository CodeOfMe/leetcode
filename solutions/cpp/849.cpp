// 849. Maximize Distance to Closest Person
#include "common.h"

class Solution {
public:
    int maxDistToClosest(vector<int>& seats) {
        int n = (int)seats.size();
        vector<int> d(n, -1);   // 空位到最近的人的距离，-1 表示未记录

        int l = 0, left = 0;
        // 正向遍历，记录到左侧最近的人的距离
        for (int i = 0; i < n; i++) {
            if (!seats[i]) { if (left) d[i] = ++l; }
            else { l = 0; left = 1; }
        }

        int r = 0, right = 0;
        // 反向遍历，若右侧更近则覆盖
        for (int i = n - 1; i >= 0; i--) {
            if (!seats[i]) { if (right && (d[i] == -1 || d[i] > r)) d[i] = ++r; }
            else { r = 0; right = 1; }
        }

        return *max_element(d.begin(), d.end());
    }
};
