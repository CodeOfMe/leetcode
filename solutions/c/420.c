// 420. 强密码检验器
#include "common.h"

static int max3(int a, int b) { return a > b ? a : b; }
static int imin(int a, int b) { return a < b ? a : b; }

int strongPasswordChecker(char *s) {
    int n = (int)strlen(s);
    // 计算缺失的类型数量
    int missing_type = 3;
    int has_lower = 0, has_upper = 0, has_digit = 0;
    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (c >= 'a' && c <= 'z') has_lower = 1;
        if (c >= 'A' && c <= 'Z') has_upper = 1;
        if (c >= '0' && c <= '9') has_digit = 1;
    }
    if (has_lower) missing_type -= 1;   // 检查小写字母
    if (has_upper) missing_type -= 1;   // 检查大写字母
    if (has_digit) missing_type -= 1;   // 检查数字

    int change = 0;  // 需要改变的操作数
    int one = 0, two = 0;  // len=3, len=2 的重复字符数量
    int p = 2;  // 开始检查从索引 2 开始

    while (p < n) {
        if (s[p] == s[p - 1] && s[p] == s[p - 2]) {  // 三个连续相同字符
            int length = 2;  // 初始化重复长度为 2
            while (p < n && s[p] == s[p - 1]) {
                length += 1;
                p += 1;
            }
            change += length / 3;  // 计算需要的操作数
            if (length % 3 == 0) one += 1;
            else if (length % 3 == 1) two += 1;
        } else {
            p += 1;  // 移动指针
        }
    }

    // 根据字符串长度计算需要的操作数
    if (n < 6) {
        return max3(missing_type, 6 - n);
    } else if (n <= 20) {
        return max3(missing_type, change);
    } else {
        int delete = n - 20;  // 计算删除的字符数量
        change -= imin(delete, one);
        change -= imin(max3(delete - one, 0), two * 2) / 2;
        change -= max3(delete - one - 2 * two, 0) / 3;
        return delete + max3(missing_type, change);
    }
}
