// 507. Perfect Number
#include "common.h"
class Solution {
public:
    bool checkPerfectNumber(int num) {
        // 只枚举到 sqrt(num)，成对累加因子 div 与 num/div；div>2 排除退化情况。
        int sm = 1, div = 2;
        while ((long long)div * div <= num) {
            if (num % div == 0) sm += div + (num / div);
            div += 1;
        }
        return sm == num && div > 2;
    }
};
