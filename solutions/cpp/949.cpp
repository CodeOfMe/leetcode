// 949. Largest Time for Given Digits
#include "common.h"
class Solution {
public:
    string largestTimeFromDigits(vector<int>& arr) {
        sort(arr.begin(), arr.end());
        int h = -1, m = -1;
        do {                                    // 枚举排列取合法最大时间
            int hh = arr[0] * 10 + arr[1], mm = arr[2] * 10 + arr[3];
            if (hh <= 23 && mm <= 59 && (hh > h || (hh == h && mm > m))) { h = hh; m = mm; }
        } while (next_permutation(arr.begin(), arr.end()));
        if (h < 0) return "";
        char buf[8];
        snprintf(buf, sizeof(buf), "%02d:%02d", h, m);
        return string(buf);
    }
};
