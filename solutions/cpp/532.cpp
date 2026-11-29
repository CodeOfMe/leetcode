// 532. K-diff Pairs in an Array
#include "common.h"
class Solution {
public:
    // 忠实移植 Python 的字典计数逻辑：用 unordered_map 记录每个数字出现次数。
    int findPairs(vector<int>& nums, int k) {
        unordered_map<int, int> dic;
        int pair = 0;
        for (long long numll : nums) {
            int num = (int)numll;
            long long mk = numll - k, pk = numll + k;   // 防 num±k 溢出
            bool in_minus = (mk >= INT_MIN && mk <= INT_MAX) && dic.count((int)mk);
            bool in_plus = (pk >= INT_MIN && pk <= INT_MAX) && dic.count((int)pk);
            bool cond = (in_minus || in_plus) &&
                        (!dic.count(num) || (k == 0 && dic[num] == 1)) && k >= 0;
            if (cond) {
                if (in_minus && k != 0) pair++;
                if (in_plus) pair++;
                if (dic.count(num)) { dic[num]++; continue; }
            }
            if (!dic.count(num)) dic[num] = 1;
        }
        return pair;
    }
};
