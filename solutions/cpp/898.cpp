// 898. Bitwise ORs of Subarrays
#include "common.h"
class Solution {
public:
    int subarrayBitwiseORs(vector<int>& A) {
        unordered_set<int> nums;                         // 所有子数组 OR 的去重集合
        unordered_set<int> pre;                           // 以“上一个元素”结尾的 OR 值集合
        for (int a : A) {
            unordered_set<int> cur;                       // {a} | {num | a}
            cur.insert(a);
            for (int num : pre) cur.insert(num | a);
            for (int v : cur) nums.insert(v);             // nums |= cur
            pre = cur;
        }
        return (int)nums.size();
    }
};
