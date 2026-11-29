// 738. Monotone Increasing Digits
#include "common.h"
class Solution {
public:
    // 从左往右扫描，记录单调不减序列的起点 pos。
    // 一旦发现某位比前一位小，就把 pos 位减 1 并把其后全部置 9。
    int monotoneIncreasingDigits(int N) {
        string n = to_string(N);
        int pos = 0;
        for (int i = 0; i < (int)n.size(); i++) {
            if (i > 0 && n[i] < n[i - 1]) {
                // 需要调整：pos 位减 1，右侧全变 9
                if (n[pos] > '1') {
                    string res = n.substr(0, pos) + char(n[pos] - 1) + string(n.size() - 1 - pos, '9');
                    return stoi(res);
                } else {
                    // pos 位为 1，减 1 后该位消失
                    return stoi(string(n.size() - 1 - pos, '9'));
                }
            } else if (i > 0 && n[i] != n[i - 1]) {
                pos = i;  // 记录第一个不满足连续相等的位置
            }
        }
        return N;
    }
};
