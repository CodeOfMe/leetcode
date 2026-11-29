// 1227. Airplane Seat Assignment Probability
#include "common.h"

double nthPersonGetsNthSeat(int n) {
    // 返回 0.5 和 1/n 中的较大者。当 n 增大时，1/n 趋近于 0，因此返回值接近 0.5。
    double v = 1.0 / (double)n;
    return v > 0.5 ? v : 0.5;
}
