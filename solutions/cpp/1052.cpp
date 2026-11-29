// 1052. Grumpy Bookstore Owner
#include "common.h"

class Solution {
public:
    // 滑动窗口求把长度 x 的愤怒时段变平静后的最大增益
    int maxSatisfied(vector<int>& customers, vector<int>& grumpy, int x) {
        int dif = 0, mx = 0;
        for (int j = 0; j < x; j++) dif += customers[j] * grumpy[j];
        mx = dif;
        for (int j = x; j < (int)grumpy.size(); j++) {
            dif += customers[j] * grumpy[j] - customers[j - x] * grumpy[j - x];
            mx = max(mx, dif);
        }
        int base = 0;
        for (int j = 0; j < (int)grumpy.size(); j++)
            if (grumpy[j] == 0) base += customers[j];
        return base + mx;
    }
};
