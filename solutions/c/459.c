// 459. Repeated Substring Pattern
#include "common.h"

// 判断字符串能否由某个子串重复构成。
// 遍历候选长度 i（从 1 到 len-1），若 len 能被 i 整除，则检查 s 是否等于 s[0..i) 重复 len/i 次。
bool repeatedSubstringPattern(char* s) {
    int len = (int)strlen(s);
    if (len <= 1) return false;
    for (int i = 2; i < len; i++) {          // 候选周期 i 为子串长度（与原 Python 解法一致）
        if (len % i != 0) continue;
        bool ok = true;
        int period = len / i;                 // 重复次数
        for (int j = i; j < len && ok; j++) {
            if (s[j] != s[j - i]) ok = false;
        }
        (void)period;
        if (ok) return true;
    }
    return false;
}
