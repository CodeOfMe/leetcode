// 507. Perfect Number
#include "common.h"

// 完数：正整数等于其所有真因子之和。
// 只枚举到 sqrt(num)，成对累加因子 div 与 num/div。
// 末尾 div > 2 用来排除 num <= 1 的退化情况。忠实还原 Python。
bool checkPerfectNumber(int num) {
    int sm = 1, div = 2;
    while ((long long)div * div <= num) {
        if (num % div == 0) sm += div + (num / div);
        div += 1;
    }
    return sm == num && div > 2;
}
