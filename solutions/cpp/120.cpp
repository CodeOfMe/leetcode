// 120. Triangle
#include "common.h"

class Solution {
public:
    // 自顶向下逐层累加，每个位置取上一层左/右较小者，返回底行最小值
    int minimumTotal(vector<vector<int>>& triangle) {
        vector<int>* prev = nullptr;         // 上一层（已就地累加后的）
        for (auto& tri : triangle) {
            if (prev) {
                for (int i = 0; i < (int)tri.size(); i++) {
                    if (i >= (int)prev->size()) {
                        // 落在上一层右侧之外，只能从左上累加
                        tri[i] += (*prev)[i - 1];
                    } else if (i == 0) {
                        // 首元素只能累加上一层首元素
                        tri[i] += (*prev)[0];
                    } else {
                        // 取上一层左、右较小者累加
                        tri[i] += min((*prev)[i - 1], (*prev)[i]);
                    }
                }
            }
            prev = &tri;                     // 更新前一层
        }
        return *min_element(triangle.back().begin(), triangle.back().end());
    }
};
