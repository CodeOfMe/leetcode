// 478. Random Point in a Circle
#include "common.h"
class Solution {
    double x, y, r;
public:
    Solution(double radius, double x_center, double y_center) {
        x = x_center; y = y_center; r = radius;
    }

    // 均匀半径 + 均匀角度 + sqrt 保证圆内均匀分布
    vector<double> randPoint() {
        double angle = ((double)rand() / RAND_MAX) * 2.0 * M_PI;  // random.uniform(0, 2*pi)
        double scale = sqrt((double)rand() / RAND_MAX);           // sqrt(random.uniform(0,1))
        return {x + r * scale * cos(angle), y + r * scale * sin(angle)};
    }
};
