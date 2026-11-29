// 386. Lexicographical Numbers
#include "common.h"
class Solution {
public:
    // 忠实还原 Python：把 1..n 按字符串形式排序
    vector<int> lexicalOrder(int n) {
        vector<int> nums(n);
        iota(nums.begin(), nums.end(), 1);
        sort(nums.begin(), nums.end(), [](int a, int b) {
            return to_string(a) < to_string(b);
        });
        return nums;
    }
};
