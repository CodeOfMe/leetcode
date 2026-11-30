// 278. First Bad Version
import java.util.*;
class Solution extends VersionControl {
    public int firstBadVersion(int n) {
        // 二分查找第一个坏版本：返回 r+1
        long l = 0, r = n;  // 用 long 防止 (l+r) 溢出
        while (l <= r) {
            long mid = (l + r) / 2;
            if (isBadVersion((int) mid))
                r = mid - 1;   // 在左半部分继续找
            else
                l = mid + 1;   // 当前不是坏版本
        }
        return (int) (r + 1);  // r 是最后一个好版本，r+1 即第一个坏版本
    }
}

// 平台预先提供的 VersionControl 基类（isBadVersion 由平台实现）。
// 为保证单文件自洽编译，这里给出最小占位定义；LeetCode 环境下由平台提供。
class VersionControl {
    boolean isBadVersion(int version) { return false; }
}
