// 495. Teemo Attacking
#include "common.h"
class Solution {
public:
    int findPoisonedDuration(vector<int>& timeSeries, int poisonDuration) {
        // 排序后逐段累加：每段贡献 (本次结束点 - 上一结束点)，重叠被裁剪。
        sort(timeSeries.begin(), timeSeries.end());
        int result = 0, upper_limit = 0;
        for (int time : timeSeries) {
            if (time > upper_limit) upper_limit = time;
            result += (time + poisonDuration - upper_limit);
            upper_limit = time + poisonDuration;
        }
        return result;
    }
};
