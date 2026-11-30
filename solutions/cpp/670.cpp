// 670. Maximum Swap
#include "common.h"

class Solution {
public:
    // 枚举所有 i<j 的交换机会，取能得到的最大数字
    int maximumSwap(int num) {
        string s = to_string(num);
        int res = num;
        for (int i = 0; i < (int)s.size() - 1; i++) {
            for (int j = i + 1; j < (int)s.size(); j++) {
                if (s[j] > s[i]) {
                    // 交换位置 i 与 j 上的数字后组成新数
                    string t = s;
                    swap(t[i], t[j]);
                    int tmp = stoi(t);
                    if (tmp > res) res = tmp;
                }
            }
        }
        return res;
    }
};
