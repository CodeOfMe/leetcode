// 306. Additive Number
#include "common.h"

class Solution {
public:
    // 枚举前两个数 (s1=num[:i], s2=num[i:j])，其余交给 DFS 校验加法序列。
    // 跳过前导零(长度>1 且以 '0' 开头)的情况，用 long long 存数值。
    using ll = long long;

    ll sub2ll(const string& s, int start, int len) {
        ll v = 0;
        for (int k = 0; k < len; k++) v = v * 10 + (s[start + k] - '0');
        return v;
    }

    int numdigits(ll x) {
        int d = 1;
        while (x >= 10) { x /= 10; d++; }
        return d;
    }

    bool dfs(const string& num, int len, ll pre1, ll pre2, int i) {
        if (i == len) return true;
        ll sm = pre1 + pre2;
        int l = numdigits(sm);
        if (len - i < l) return false;
        ll nw = sub2ll(num, i, l);
        return nw == sm && dfs(num, len, pre2, nw, i + l);
    }

    bool isAdditiveNumber(string num) {
        int len = num.size();
        for (int i = 1; i <= len - 2; i++) {
            if (num[0] == '0' && i > 1) break;
            ll p1 = sub2ll(num, 0, i);
            for (int j = i + 1; j <= len - 1; j++) {
                if (num[i] == '0' && (j - i) > 1) break;
                ll p2 = sub2ll(num, i, j - i);
                if (dfs(num, len, p1, p2, j)) return true;
            }
        }
        return false;
    }
};
