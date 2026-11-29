// 709. To Lower Case
#include "common.h"

// 把大写字母转成小写，其它字符不变
char* toLowerCase(char* s) {
    for (int i = 0; s[i]; i++) {
        if (s[i] >= 65 && s[i] <= 90) s[i] = s[i] + 32;
    }
    return s;
}
