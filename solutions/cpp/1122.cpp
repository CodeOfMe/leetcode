// 1122. 数组的相对排序
#include "common.h"
class Solution {
public:
    // 相对排序数组：arr1 中出现在 arr2 的元素按 arr2 顺序排列，
    // 其余元素排在后面并按升序。
    vector<int> relativeSortArray(vector<int>& arr1, vector<int>& arr2) {
        unordered_map<int, int> pos;
        for (int i = 0; i < (int)arr2.size(); i++) pos[arr2[i]] = i;
        int m = (int)arr2.size();

        vector<int> arr = arr1;
        // key 函数：在 arr2 中的用其索引位置，不在的用 len(arr2) + x
        sort(arr.begin(), arr.end(), [&](int a, int b) {
            int ka = pos.count(a) ? pos[a] : m + a;
            int kb = pos.count(b) ? pos[b] : m + b;
            return ka < kb;
        });
        return arr;
    }
};
