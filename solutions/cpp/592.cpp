// 592. Fraction Addition
#include "common.h"

class Solution {
    static long long gcd(long long a, long long b) {
        a = llabs(a); b = llabs(b);
        while (b) { long long t = a % b; a = b; b = t; }
        return a;
    }
    static long long lcm(long long x, long long y) {
        if (x == 0 || y == 0) return 0;
        long long v = x / gcd(x, y);
        if (v < 0) v = -v;
        return v * y;
    }

    // 解析字符串中的一个分数片段
    pair<long long, long long> calc(const string& e, int i) {
        int n = (int)e.size();
        int l = i - 1, r = i + 1;
        while (l > 0 && isdigit(e[l - 1])) l -= 1;
        while (r < n - 1 && isdigit(e[r + 1])) r += 1;
        long long num = stoll(e.substr(l, i - l));
        if (l > 0 && e[l - 1] == '-') num = -num;
        long long den = stoll(e.substr(i + 1, r - i));
        return {num, den};
    }

public:
    string fractionAddition(string expression) {
        long long num = 0, den = 1;
        bool started = false;
        for (int i = 0; i < (int)expression.size(); i++) {
            if (expression[i] == '/') {
                auto [l2, d2] = calc(expression, i);
                if (!started) {
                    num = l2; den = d2; started = true;
                } else {
                    long long newD = lcm(den, d2);
                    long long newN = num * (newD / den) + l2 * (newD / d2);
                    if (newN) {
                        long long g = gcd(newD, newN);
                        num = newN / g;
                        den = newD / g;
                    } else {
                        num = 0; den = 1;
                    }
                }
            }
        }
        return to_string(num) + "/" + to_string(den);
    }
};
