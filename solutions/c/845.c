// 845. Longest Mountain in Array
#include "common.h"

// 枚举山顶 i（比左右邻居都大），向两侧扩展找边界，更新最长山脉长度。
int longestMountain(int* A, int ASize) {
    int res = 0;
    for (int i = 1; i + 1 < ASize; i++) {
        if (A[i] > A[i - 1] && A[i] > A[i + 1]) {
            int l = i, r = i;
            while (l > 0 && A[l] > A[l - 1]) l--;
            while (r + 1 < ASize && A[r] > A[r + 1]) r++;
            if (r - l + 1 > res) res = r - l + 1;
        }
    }
    return res;
}
