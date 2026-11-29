// 926. Flip String to Monotone Increasing
#include "common.h"
class Solution {
public:
    // res/cur 初始为 s 中 '0' 的个数（全翻成 1 的成本），逐字符更新最小翻转数
    int minFlipsMonoIncr(string s) {
        int res = count(s.begin(), s.end(), '0');
        int cur = res;
        for (char c : s) {
            int nres, ncur;
            if (c == '1') { nres = res; ncur = cur + 1; }   // (res, cur+1)
            else { nres = min(res, cur - 1); ncur = cur - 1; } // (min(res,cur-1), cur-1)
            res = nres; cur = ncur;
        }
        return res;
    }
};
