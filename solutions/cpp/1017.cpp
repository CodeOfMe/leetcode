// 1017. Convert to Base -2
#include "common.h"
class Solution {
public:
    // 负二进制转换：反复对 -2 做带余除法（Python divmod 语义），
    // 余数为负时调整 n+=1, rem+=2。
    string baseNeg2(int n) {
        string bits;
        while (n != 0) {
            int q = n / -2;
            int rem = n - q * -2; // C 截断除法，rem 符号随被除数
            if (rem < 0) { q += 1; rem += 2; }
            bits += char('0' + rem);
            n = q;
        }
        if (bits.empty()) return "0";
        reverse(bits.begin(), bits.end());
        return bits;
    }
};
