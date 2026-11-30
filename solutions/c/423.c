// 423. 从英文中重建数字
#include "common.h"

char *originalDigits(char *s) {
    // 统计每个字母的出现次数
    int cnt[26] = {0};
    for (int i = 0; s[i]; i++) cnt[s[i] - 'a']++;
    #define C(ch) (cnt[(ch) - 'a'])
    int c0 = C('z');                            // zero
    int c1 = C('o') - C('z') - C('w') - C('u');  // one
    int c2 = C('w');                            // two
    int c3 = C('h') - C('g');                   // three
    int c4 = C('u');                            // four
    int c5 = C('f') - C('u');                   // five
    int c6 = C('x');                            // six
    int c7 = C('s') - C('x');                   // seven
    int c8 = C('g');                            // eight
    int c9 = C('i') - C('x') - C('g') - C('f') + C('u'); // nine
    #undef C

    int total = c0 + c1 + c2 + c3 + c4 + c5 + c6 + c7 + c8 + c9;
    char *res = (char *)malloc(sizeof(char) * (total + 1));
    int k = 0;
    const int cc[10] = {c0, c1, c2, c3, c4, c5, c6, c7, c8, c9};
    for (int d = 0; d < 10; d++)
        for (int t = 0; t < cc[d]; t++)
            res[k++] = (char)('0' + d);
    res[k] = '\0';
    return res;
}
