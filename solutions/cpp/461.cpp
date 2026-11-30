// 461. Hamming Distance
#include "common.h"

class Solution {
public:
    // 把两者当 32 位二进制串，统计对应位不同的位数
    int hammingDistance(int x, int y) {
        int d = 0;
        for (int i = 0; i < 32; i++) {
            if (((x >> i) & 1) != ((y >> i) & 1)) d++;
        }
        return d;
    }
};
