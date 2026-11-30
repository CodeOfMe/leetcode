// 904. Fruit Into Baskets
#include "common.h"
class Solution {
public:
    // 滑动窗口：last 记录每种水果最后出现的位置。
    // 当已记录 2 种水果且当前水果是新种类时，丢弃最后出现最早的那种，
    // 左指针 i 移到该位置之后。res 取窗口最大长度。
    int totalFruit(vector<int>& tree) {
        int res = 0, i = 0;
        unordered_map<int, int> last;
        for (int j = 0; j < (int)tree.size(); j++) {
            int val = tree[j];
            // 当前已记录 2 种且当前水果未出现过：丢弃最后出现最早的那种
            if (last.size() == 2 && !last.count(val)) {
                // 求两种水果里最后出现最早的位置 pre
                auto it0 = last.begin();
                auto it1 = next(it0);
                int pre = min(it0->second, it1->second);
                i = pre + 1;
                last.erase(tree[pre]);
            }
            last[val] = j;
            res = max(res, j - i + 1);
        }
        return res;
    }
};
