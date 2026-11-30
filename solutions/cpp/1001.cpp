// 1001. Grid Illumination
#include "common.h"

class Solution {
public:
    vector<int> gridIllumination(int N, vector<vector<int>>& lamps, vector<vector<int>>& queries) {
        // 初始化灯的状态集合和方向计数器
        unordered_set<long long> lampsOn;
        unordered_map<int, int> rowsOn, colsOn;
        unordered_map<int, int> diagOnTopLeftBottomRight;  // 主对角线：c - r
        unordered_map<int, int> diagOnBottomLeftTopRight;  // 副对角线：c + r - N

        auto key = [](int r, int c) -> long long {
            return ((long long)r << 32) | (unsigned int)c;
        };

        // 将所有开启的灯的位置加入集合，并更新方向计数器
        for (auto& p : lamps) {
            int r = p[0], c = p[1];
            if (lampsOn.count(key(r, c))) continue; // 去重，避免重复计数
            lampsOn.insert(key(r, c));
            rowsOn[r] += 1;
            colsOn[c] += 1;
            diagOnTopLeftBottomRight[c - r] += 1;
            diagOnBottomLeftTopRight[c + r - N] += 1;
        }

        vector<int> result;
        // 对每个查询位置进行检查
        for (auto& q : queries) {
            int r = q[0], c = q[1];
            if (rowsOn[r] > 0 || colsOn[c] > 0 ||
                diagOnTopLeftBottomRight[c - r] > 0 ||
                diagOnBottomLeftTopRight[c + r - N] > 0) {
                result.push_back(1); // 灯照亮
            } else {
                result.push_back(0); // 灯未照亮
            }

            // 检查周围（含自身）九宫格内的灯并熄灭、更新状态
            static const int dr[9] = {0, 0, 0, -1, -1, -1, 1, 1, 1};
            static const int dc[9] = {0, -1, 1, 0, -1, 1, 0, -1, 1};
            for (int k = 0; k < 9; k++) {
                int nr = r + dr[k], nc = c + dc[k];
                long long kk = key(nr, nc);
                if (lampsOn.count(kk)) {
                    lampsOn.erase(kk);
                    rowsOn[nr] -= 1;
                    colsOn[nc] -= 1;
                    diagOnTopLeftBottomRight[nc - nr] -= 1;
                    diagOnBottomLeftTopRight[nc + nr - N] -= 1;
                }
            }
        }
        return result;
    }
};
