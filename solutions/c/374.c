// 374. Guess Number Higher or Lower
#include "common.h"

// guess 是评测方提供的 API：猜小了返回 1，猜大了返回 -1，猜中返回 0。
extern int guess(int num);

// 二分查找。Python 里 g 初值 1 让循环至少进入一次；(l+r)//2 对正数即整除。
int guessNumber(int n) {
    int l = 1, r = n, g = 1, m = 1;
    while (g != 0 && l <= r) {
        m = l + (r - l) / 2;
        g = guess(m);
        if (g == 1) l = m + 1;
        else r = m;
    }
    return m;
}
