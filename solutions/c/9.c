// 9. Palindrome Number
#include "common.h"

// 判断一个整数是否为回文数：转成字符串与反转比较（负数含 '-' 自然不为回文）
bool isPalindrome(int x) {
    char buf[16];
    sprintf(buf, "%d", x);   // str(x)
    int n = strlen(buf);
    for (int i = 0; i < n / 2; i++)
        if (buf[i] != buf[n - 1 - i]) return false;
    return true;
}
