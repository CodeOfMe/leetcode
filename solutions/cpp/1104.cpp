// 1104. 二叉树寻路
#include "common.h"
class Solution {
public:
    // 解决给定标签在之字形排序树中路径的问题。
    // label: 标签值；返回从根节点到该标签的路径列表
    vector<int> pathInZigZagTree(int label) {
        vector<int> res(1, label);  // 初始化结果列表，包含最终的目标标签

        while (label != 1) {
            // 计算当前标签所在层数：满足 2^d <= label < 2^(d+1) 的 d
            int d = 0;
            while ((1 << (d + 1)) <= label) d++;
            // 偏移量：根据之字形排序树特性，计算相对于该层的镜像偏移
            int offset = (1 << (d + 1)) - label - 1;
            // 通过公式重新计算父节点的标签值
            label = ((1 << d) + offset) / 2;

            // 将当前更新后的标签添加到结果列表的开头
            res.insert(res.begin(), label);
        }

        return res;
    }
};
