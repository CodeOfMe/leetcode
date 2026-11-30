// 405. Convert a Number to Hexadecimal
#include "common.h"

// 将给定的整数转换为16进制字符串
char* toHex(int num) {
    if (num == 0) {
        char* r = (char*)malloc(2);
        r[0] = '0'; r[1] = '\0';
        return r;
    }
    // 用于映射16进制字符
    const char* mp = "0123456789abcdef";
    char buf[9];
    // 处理8次循环，int 型整数最多用8个16进制位表示
    for (int i = 7; i >= 0; i--) {
        buf[i] = mp[num & 15];   // 取最低四位进行转换
        num >>= 4;               // 向右移动4位，处理下一位
    }
    buf[8] = '\0';
    // 移除前导零
    int s = 0;
    while (buf[s] == '0') s++;
    int len = 8 - s;
    char* res = (char*)malloc(len + 1);
    memcpy(res, buf + s, len);
    res[len] = '\0';
    return res;
}
