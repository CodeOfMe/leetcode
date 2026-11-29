// 1189. Maximum Number of Balloons
#include "common.h"

// 统计 text 中各关键字符出现次数，除以 "balloon" 中对应字符数量，取最小值
int maxNumberOfBalloons(char* text) {
    int cnt[26] = {0};
    for (char* p = text; *p; p++) cnt[*p - 'a']++;
    // "ballo" 对应 'b','a','l','o' 在 "balloon" 中的次数：1,1,2,2
    int b = cnt['b' - 'a'];
    int a = cnt['a' - 'a'];
    int l = cnt['l' - 'a'] / 2;
    int o = cnt['o' - 'a'] / 2;
    int n = cnt['n' - 'a'];
    int res = b;
    if (a < res) res = a;
    if (l < res) res = l;
    if (o < res) res = o;
    if (n < res) res = n;
    return res;
}
