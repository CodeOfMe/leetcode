// 278. First Bad Version
#include "common.h"

// isBadVersion 是平台预先定义的 API，这里 extern 声明
extern bool isBadVersion(int version);

// 二分查找第一个坏版本：返回 r+1
int firstBadVersion(int n) {
    long l = 0, r = n;  // 用 long 防止 (l+r) 溢出
    while (l <= r) {
        long mid = (l + r) / 2;
        if (isBadVersion((int)mid))
            r = mid - 1;   // 在左半部分继续找
        else
            l = mid + 1;   // 当前不是坏版本
    }
    return (int)(r + 1);   // r 是最后一个好版本，r+1 即第一个坏版本
}
