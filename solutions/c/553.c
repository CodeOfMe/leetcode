// 553. Optimal Division
#include "common.h"

// 给定除法表达式，加括号使结果最大。规律：a/(b/c/d/...) 最大，故把除首元素外的全部包进括号
char* optimalDivision(int* nums, int numsSize) {
    // 只有一个数字，直接返回其字符串形式
    if (numsSize == 1) {
        char* out = (char*)malloc(16);
        sprintf(out, "%d", nums[0]);
        return out;
    }
    // 两个数字，直接 a/b
    if (numsSize == 2) {
        char* out = (char*)malloc(32);
        sprintf(out, "%d/%d", nums[0], nums[1]);
        return out;
    }
    // 长度大于 2：a/(b/c/d/...)
    char* out = (char*)malloc(16 * numsSize + 8);
    int pos = 0;
    pos += sprintf(out + pos, "%d/(", nums[0]);
    for (int i = 1; i < numsSize; i++) {
        if (i > 1) out[pos++] = '/';
        pos += sprintf(out + pos, "%d", nums[i]);
    }
    out[pos++] = ')';
    out[pos] = '\0';
    return out;
}
