// 1053. Previous Permutation With One Swap
#include "common.h"

class Solution {
public:
    // 从右往左扫描，维护 (值, 下标) 有序表。插入 (A[i], i) 后若前面有元素，
    // 该元素值必严格小于 A[i]（等值下标更大排在后面），交换并结束。
    vector<int> prevPermOpt1(vector<int>& A) {
        vector<pair<int, int>> pre; // 升序的 (值, 下标)
        for (int i = (int)A.size() - 1; i >= 0; i--) {
            auto it = lower_bound(pre.begin(), pre.end(), make_pair(A[i], i));
            int pos = it - pre.begin();
            pre.insert(it, {A[i], i});
            if (pos > 0) {
                int j = pre[pos - 1].second;
                swap(A[i], A[j]);
                break;
            }
        }
        return A;
    }
};
