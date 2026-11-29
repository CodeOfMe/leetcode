// 67. Add Binary
#include "common.h"

// 逐位从右向左相加二进制字符串
char* addBinary(char* a, char* b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    int max = la > lb ? la : lb;
    char* res = (char*)malloc(sizeof(char) * (max + 2));
    int carry = 0, k = max + 1;
    int i = la - 1, j = lb - 1;
    while (i >= 0 || j >= 0 || carry) {
        int x = i >= 0 ? a[i--] - '0' : 0;
        int y = j >= 0 ? b[j--] - '0' : 0;
        int s = x + y + carry;
        res[--k] = '0' + (s % 2);
        carry = s / 2;
    }
    res[max + 1] = '\0';
    return &res[k];
}
