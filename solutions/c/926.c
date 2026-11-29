// 926. Flip String to Monotone Increasing
#include "common.h"

// res/cur 初始为 s 中 "0" 的个数（全翻成 1 的成本），逐字符更新最小翻转数
int minFlipsMonoIncr(char* s) {
    int res = 0, cur = 0;
    for (int i = 0; s[i]; i++) if (s[i] == '0') { res++; cur++; }
    for (int i = 0; s[i]; i++) {
        int nres, ncur;
        if (s[i] == '1') {
            nres = res;          // c=='1': (res, cur+1)
            ncur = cur + 1;
        } else {
            nres = (res < cur - 1) ? res : cur - 1;  // c=='0': (min(res,cur-1), cur-1)
            ncur = cur - 1;
        }
        res = nres; cur = ncur;
    }
    return res;
}
