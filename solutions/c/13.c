// 13. Roman to Integer
#include "common.h"

// 罗马数字映射
static int val(char c) {
    switch (c) {
        case 'M': return 1000;
        case 'D': return 500;
        case 'C': return 100;
        case 'L': return 50;
        case 'X': return 10;
        case 'V': return 5;
        default: return 1;  // 'I'
    }
}

int romanToInt(char* s) {
    int n = strlen(s);
    int sm = 0;
    int pre = val('I');  // 初始前一个字符视为 'I'
    for (int i = n - 1; i >= 0; i--) {  // 反向遍历
        int v = val(s[i]);
        if (v < pre) sm -= v;  // 比后一位小则减
        else sm += v;
        pre = v;
    }
    return sm;
}
