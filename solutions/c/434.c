// 434. Number of Segments in a String
#include "common.h"

// 统计由空格分隔的单词个数，等价于 Python 的 len(s.split())
int countSegments(char* s) {
    int res = 0;
    int inWord = 0;
    for (char* p = s; *p; p++) {
        if (*p == ' ') {
            inWord = 0;
        } else if (!inWord) {
            inWord = 1;
            res++;
        }
    }
    return res;
}
