// 202. Happy Number
#include "common.h"

// 用开放寻址哈希集合记录已经出现过的数字，避免重复计算（对应 Python 里的 set）
static int digitSquareSum(int n) {
    int s = 0;
    while (n > 0) {
        int d = n % 10;   // 取当前数字的每一位字符
        s += d * d;       // 计算每个字符的平方和
        n /= 10;
    }
    return s;
}

bool isHappy(int n) {
    // 集合 mem 记录出现过的数字，检测循环
    int mem[1024];        // 平方和增长有限，1024 槽足够
    for (int i = 0; i < 1024; i++) mem[i] = -1;

    while (n != 1) {
        n = digitSquareSum(n);

        // 在 mem 里查找 n（线性探测开放寻址）
        int h = n % 1024;
        int found = 0;
        while (mem[h] != -1) {
            if (mem[h] == n) { found = 1; break; }
            h = (h + 1) % 1024;
        }
        if (found) return false;   // 出现过，进入循环，不是快乐数
        mem[h] = n;                // 否则加入集合
    }
    return true;
}
