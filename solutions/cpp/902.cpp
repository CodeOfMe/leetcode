// 902. Numbers At Most N Given Digit Set
#include "common.h"
class Solution {
public:
    int atMostNGivenDigitSet(vector<string>& D, int N) {
        string s = to_string(N);
        auto less = [&](char c) {                        // D 中比 c 小的数字个数
            int cnt = 0;
            for (string& x : D) if (x[0] < c) cnt++;
            return cnt;
        };
        int d = D.size(), cnt = 0, l = (int)s.size();
        for (int i = 1; i < l; i++) {                    // 位数严格小于 N 的所有组合
            int p = 1; for (int k = 0; k < i; k++) p *= d;
            cnt += p;
        }
        for (int i = 0; i < l; i++) {
            int p = 1; for (int k = 0; k < l - i - 1; k++) p *= d;
            cnt += less(s[i]) * p;                       // 首位取更小数字的组合
            bool inD = false;
            for (string& x : D) if (x[0] == s[i]) inD = true;
            if (!inD) break;                             // 该位无法匹配，停止
            if (i == l - 1) cnt += 1;                    // 完全等于 N
        }
        return cnt;
    }
};
