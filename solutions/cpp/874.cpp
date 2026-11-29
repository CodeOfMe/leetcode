// 874. Walking Robot Simulation
#include "common.h"

class Solution {
public:
    // 方向 下/左/上/右，d 为当前方向索引；障碍物用 set 查找
    int robotSim(vector<int>& commands, vector<vector<int>>& obstacles) {
        int dirs[4][2] = {{-1, 0}, {0, -1}, {1, 0}, {0, 1}};
        set<pair<int, int>> obs;
        for (auto& o : obstacles) obs.insert({o[0], o[1]});

        int i = 0, j = 0, d = 3, mx = 0;
        for (int command : commands) {
            if (command == -2) {            // 右转
                d = (d + 1) % 4;
            } else if (command == -1) {     // 左转
                d = (d - 1 + 4) % 4;
            } else {
                int x = dirs[d][0], y = dirs[d][1];
                while (command && !obs.count({i + x, j + y})) {
                    i += x;
                    j += y;
                    command--;
                }
            }
            mx = max(mx, i * i + j * j);
        }
        return mx;
    }
};
