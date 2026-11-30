// 401. Binary Watch
#include "common.h"
#include <cstdio>
class Solution {
public:
    vector<string> readBinaryWatch(int num) {
        // 遍历小时 0..11 与分钟 0..59，统计二进制里 1 的个数之和等于 num 的组合
        vector<string> res;
        for (int h = 0; h < 12; h++) {
            for (int m = 0; m < 60; m++) {
                if (__builtin_popcount(h) + __builtin_popcount(m) == num) {
                    char buf[6];
                    snprintf(buf, sizeof(buf), "%d:%02d", h, m);
                    res.push_back(buf);
                }
            }
        }
        return res;
    }
};
