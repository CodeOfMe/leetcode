// 481. Magical String
#include "common.h"
class Solution {
public:
    // 魔数串：初始 s="1"，two 交替决定追加 2 或 1；按 s[i] 决定追加个数，统计 1 的个数 cnt
    int magicalString(int n) {
        if (n <= 0) return 0;
        int cnt = 0;
        string s = "1";
        bool two = true;
        for (int i = 0; i < n - 1; i++) {
            if (s[i] == '1') {
                cnt += 1;
                s += two ? "2" : "1";
            } else {
                s += two ? "22" : "11";
            }
            two = !two;
        }
        return (n != 1) ? cnt : 1;
    }
};
