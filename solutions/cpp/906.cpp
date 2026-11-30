// 906. Super Palindromes
#include "common.h"
class Solution {
public:
    // 判断 v 的十进制表示是否为回文
    static bool isPal(long long v) {
        string s = to_string(v);
        string r = s;
        reverse(r.begin(), r.end());
        return s == r;
    }

    // 由根 i 构造回文：odd=false 得 x + reverse(x)；odd=true 得 x + reverse(x 去掉末位)
    static long long buildPal(long long i, bool odd) {
        string x = to_string(i);
        string out = x;
        int start = odd ? (int)x.size() - 2 : (int)x.size() - 1;
        for (int t = start; t >= 0; t--) out += x[t];
        return stoll(out);
    }

    int superpalindromesInRange(string left, string right) {
        long long L = stoll(left);
        long long R = stoll(right);

        // 计算左右边界的平方根并取整
        long long left_sqrt = (long long)floor(sqrt((double)L));
        long long right_sqrt = (long long)ceil(sqrt((double)R));

        // 根据平方根的位数与奇偶性，确定回文根的位数范围
        int n1 = (int)to_string(left_sqrt).size();
        int n2 = (int)to_string(right_sqrt).size();
        n1 = (n1 % 2 == 0) ? n1 / 2 : n1 / 2 + 1;
        n2 = (n2 % 2 == 0) ? n2 / 2 : n2 / 2 + 1;

        // 回文根的起始与结束值：start = 10^(n1-1)，end = 10^n2
        long long start = 1; for (int t = 0; t < n1 - 1; t++) start *= 10;
        long long end = 1;   for (int t = 0; t < n2; t++) end *= 10;

        int ans = 0;
        for (long long i = start; i < end; i++) {
            string x = to_string(i);
            long long num1 = buildPal(i, false);
            long long num2 = (x.size() % 2 == 1) ? buildPal(i, true) : 0;
            long long nums[2] = {num1, num2};
            for (long long num : nums) {
                if (num == 0) continue;
                // num > 1e9 时 num*num > 1e18 >= R，必不落在 [L,R]，跳过避免溢出
                if (num > 1000000000LL) continue;
                long long cand = num * num;
                if (L <= cand && cand <= R && isPal(cand)) ans++;
            }
        }
        return ans;
    }
};
