// 89. Gray Code
#include "common.h"
class Solution {
public:
    // 生成 n 位格雷码序列：镜像反射法，逐位把已有序列逆序后加上对应 2 的幂
    vector<int> grayCode(int n) {
        vector<int> results;
        results.push_back(0); // 起点为 0

        for (int i = 0; i < n; i++) {
            // 对当前序列逆序，并加上当前位的 2 的幂后追加
            int add = 1 << i;
            int len = (int)results.size();
            for (int j = len - 1; j >= 0; j--)
                results.push_back(results[j] + add);
        }

        return results;
    }
};
