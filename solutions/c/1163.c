// 1163. Last Substring in Lexicographical Order
#include "common.h"

// 忠实还原 Python：对所有后缀取字典序最大者。
// 最大后缀的首字符必为全局最大字符，故只在等于该字符的位置比较后缀。
char* lastSubstring(char* s) {
    int n = (int)strlen(s);
    char maxc = s[0];
    for (int i = 1; i < n; i++) if (s[i] > maxc) maxc = s[i];
    int best = 0;
    for (int i = 1; i < n; i++) {
        if (s[i] == maxc && strcmp(s + i, s + best) > 0) best = i;
    }
    return s + best;
}
