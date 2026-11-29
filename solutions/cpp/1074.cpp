// 1074. Number of Submatrices That Sum to Target
#include "common.h"
class Solution {
public:
    int numSubmatrixSumTarget(vector<vector<int>>& matrix, int target) {
        int m = matrix.size(), n = matrix[0].size();

        // 对每一行进行前缀和优化
        for (auto& row : matrix)
            for (int i = 1; i < n; i++)
                row[i] += row[i - 1];

        int res = 0;
        // 遍历所有可能的子矩阵列范围
        for (int left = 0; left < n; left++) {
            for (int right = left; right < n; right++) {
                unordered_map<int, int> c; // 哈希表记录前缀和出现的次数
                c[0] = 1;
                int cur = 0; // 当前子矩阵的累计和

                // 遍历所有行
                for (auto& row : matrix) {
                    // 计算当前子矩形单行的和
                    cur += row[right] - (left ? row[left - 1] : 0);
                    // 利用哈希表快速查找是否存在满足条件的前缀和
                    auto it = c.find(cur - target);
                    if (it != c.end()) res += it->second;
                    c[cur]++; // 更新哈希表
                }
            }
        }
        return res;
    }
};
