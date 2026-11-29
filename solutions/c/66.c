// 66. Plus One
#include "common.h"

// 对表示数字的数组加 1，处理进位
int* plusOne(int* digits, int digitsSize, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * (digitsSize + 1));
    for (int i = 0; i < digitsSize; i++) res[i + 1] = digits[i];
    res[0] = 0;
    int carry = 1;
    for (int i = digitsSize; i >= 0 && carry; i--) {
        int sum = res[i] + carry;
        res[i] = sum % 10;
        carry = sum / 10;
    }
    if (res[0] == 0) {
        for (int i = 0; i < digitsSize; i++) res[i] = res[i + 1];
        *returnSize = digitsSize;
    } else {
        *returnSize = digitsSize + 1;
    }
    return res;
}
