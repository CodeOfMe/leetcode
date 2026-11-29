// 949. Largest Time for Given Digits
#include "common.h"

char* largestTimeFromDigits(int* arr, int arrSize) {
    (void)arrSize;
    // 枚举 4 个数字的全部排列，取合法的最大时间
    int h = -1, m = -1;
    for (int a = 0; a < 4; a++)
      for (int b = 0; b < 4; b++) { if (b == a) continue;
        for (int c = 0; c < 4; c++) { if (c == a || c == b) continue;
          int d = 6 - a - b - c; // 剩余最后一个下标
          int hh = arr[a] * 10 + arr[b];
          int mm = arr[c] * 10 + arr[d];
          if (hh <= 23 && mm <= 59 && (hh > h || (hh == h && mm > m))) {
              h = hh; m = mm;
          }
        }
      }
    char* res = (char*)malloc(6);
    if (h < 0) { res[0] = '\0'; return res; } // 无合法时间返回空串
    sprintf(res, "%02d:%02d", h, m);
    return res;
}
