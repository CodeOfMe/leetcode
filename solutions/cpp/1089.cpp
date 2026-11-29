// 1089. Duplicate Zeros
#include "common.h"
class Solution {
public:
    // 直接在原数组上操作，不返回任何值。遍历数组并处理 0 元素的复制逻辑。
    // 忠实还原 Python：先复制原数组副本，再按副本写入 arr。
    void duplicateZeros(vector<int>& arr) {
        vector<int> copy = arr;
        int i = 0, n = (int)arr.size();
        for (int num : copy) {
            if (i >= n) break;
            arr[i] = num;
            if (num == 0) {
                i += 1;
                if (i < n) arr[i] = num;
            }
            i += 1;
        }
    }
};
