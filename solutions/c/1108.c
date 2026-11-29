// 1108. Defanging an IP Address
#include "common.h"

// 把每个 '.' 替换成 "[.]"，分配新串
char* defangIPaddr(char* address) {
    int n = (int)strlen(address);
    char* res = (char*)malloc(n * 3 + 1);
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (address[i] == '.') {
            res[k++] = '[';
            res[k++] = '.';
            res[k++] = ']';
        } else {
            res[k++] = address[i];
        }
    }
    res[k] = '\0';
    return res;
}
