// 1090. Largest Values From Labels
#include "common.h"
class Solution {
public:
    // 用最大堆按 value 贪心选取，忠实还原 Python 的堆解法。
    int largestValsFromLabels(vector<int>& values, vector<int>& labels, int num_wanted, int use_limit) {
        unordered_map<int, int> cnt; // 记录每个标签的使用次数

        // 构建最大堆（按 value），堆元素为 (value, label)
        priority_queue<pair<int, int>> heap;
        for (int i = 0; i < (int)values.size(); i++)
            heap.push({values[i], labels[i]});

        int use = 0, sm = 0; // 使用次数和总和
        // 当剩余想要的数量大于零且堆中还有元素时
        while (use < num_wanted && !heap.empty()) {
            auto [a, b] = heap.top(); heap.pop(); // 弹出当前最大的值及其标签
            if (cnt[b] < use_limit) { // 检查该标签是否已达到限制
                sm += a;              // 更新总和
                use += 1;             // 增加使用次数
                cnt[b] += 1;          // 标记此标签已被使用一次
            }
        }
        return sm;
    }
};
