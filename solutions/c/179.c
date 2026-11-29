// 179. Largest Number
#include "common.h"
#include <stdio.h>

// 把整数转成字符串
static void itoa_local(int x, char* out) {
    char tmp[12]; int t = 0;
    if (x == 0) { out[0] = '0'; out[1] = 0; return; }
    int neg = x < 0; if (neg) x = -x;
    while (x) { tmp[t++] = '0' + x % 10; x /= 10; }
    int k = 0; if (neg) out[k++] = '-';
    while (t) out[k++] = tmp[--t];
    out[k] = 0;
}

// 按 "b+a" 与 "a+b" 的字典序决定拼接顺序，插入排序：大的在前
// 最后拼成一个数并去掉前导零
char* largestNumber(int* nums, int numsSize) {
    char** s = (char**)malloc(sizeof(char*) * numsSize);
    for (int i = 0; i < numsSize; i++) {
        s[i] = (char*)malloc(16);
        itoa_local(nums[i], s[i]);
    }
    for (int i = 1; i < numsSize; i++) {
        char* key = s[i]; int j = i - 1;
        while (j >= 0) {
            char ab[64], ba[64];
            snprintf(ab, sizeof ab, "%s%s", s[j], key);
            snprintf(ba, sizeof ba, "%s%s", key, s[j]);
            if (strcmp(ba, ab) > 0) { s[j + 1] = s[j]; j--; }
            else break;
        }
        s[j + 1] = key;
    }
    // 拼接结果，去掉前导零（全零时保留一个 '0'）
    char* buf = (char*)malloc(16 * numsSize + 1);
    buf[0] = 0;
    for (int i = 0; i < numsSize; i++) strcat(buf, s[i]);
    char* p = buf; while (*p == '0' && *(p + 1)) p++;
    char* res = (char*)malloc(strlen(p) + 1);
    strcpy(res, p);
    free(buf);
    for (int i = 0; i < numsSize; i++) free(s[i]);
    free(s);
    return res;
}
