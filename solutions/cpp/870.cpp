// 870. Advantage Shuffle
#include "common.h"
class Solution {
public:
    // 贪心：A 从大到小尽量大于 B 的每个值，否则留作“废牌”填充剩余位置
    vector<int> advantageCount(vector<int>& A, vector<int>& B) {
        sort(A.begin(), A.end(), greater<int>()); // A 降序

        vector<int> non;             // 未分配（废牌）
        vector<int> res(A.size(), -1); // 结果哨兵 -1

        // 将 B 按 (值, 原下标) 升序处理
        vector<pair<int, int>> pb;
        for (int i = 0; i < (int)B.size(); i++) pb.push_back({B[i], i});
        sort(pb.begin(), pb.end());

        // 逐一处理：A 从尾部（最小）弹出 <= b 的作为废牌，再用剩余最大值压制 b
        int aEnd = (int)A.size();
        for (auto& [b, i] : pb) {
            while (aEnd > 0 && A[aEnd - 1] <= b) {
                non.push_back(A[aEnd - 1]);
                aEnd--;
            }
            if (aEnd > 0) {
                res[i] = A[aEnd - 1]; // 用当前最大值压制 b
                aEnd--;
            } else {
                break; // A 用尽
            }
        }
        // 把废牌填入尚未赋值的位置
        for (int i = 0; i < (int)res.size(); i++)
            if (res[i] == -1) { res[i] = non.back(); non.pop_back(); }

        return res;
    }
};
