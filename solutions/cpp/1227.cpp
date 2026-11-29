// 1227. Airplane Seat Assignment Probability
#include "common.h"

class Solution {
public:
    double nthPersonGetsNthSeat(int n) {
        // 返回 0.5 和 1/n 中的较大者。当 n 增大时，1/n 趋近于 0，因此返回值接近 0.5。
        return std::max(0.5, 1.0 / n);
    }
};
