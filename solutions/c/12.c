// 12. Integer to Roman
#include "common.h"

// 按 Python 题解思路：逐位（千/百/十/个）拼接，用「末两位」判断处理特殊组合
char* intToRoman(int num) {
    char* s = (char*)malloc(24);
    int len = 0;
    s[0] = '\0';
    #define APPEND(str) do { strcat(s, (str)); len += strlen(str); } while (0)
    #define REPEAT(ch, k) do { for (int _ = 0; _ < (k); _++) { char t[2] = { (ch), 0 }; APPEND(t); } } while (0)
    #define TAIL_IS(eq) (len >= 2 && s[len - 2] == (eq)[0] && s[len - 1] == (eq)[1])

    REPEAT('M', num / 1000);                         // 千位
    if (num % 1000 >= 900) APPEND("CM"); else REPEAT('D', (num % 1000) / 500);
    if ((num % 500 >= 400) && !TAIL_IS("CM")) APPEND("CD"); else REPEAT('C', (num % 500) / 100);
    if (num % 100 >= 90) APPEND("XC"); else REPEAT('L', (num % 100) / 50);
    if ((num % 50 >= 40) && !TAIL_IS("XC")) APPEND("XL"); else REPEAT('X', (num % 50) / 10);
    if (num % 10 >= 9) APPEND("IX"); else REPEAT('V', (num % 10) / 5);
    if ((num % 5 >= 4) && !TAIL_IS("IX")) APPEND("IV"); else REPEAT('I', num % 5);
    return s;
}
