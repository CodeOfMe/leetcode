// 44. Wildcard Matching
#include "common.h"

bool isMatch(char* s, char* p) {
    // 贪心双指针 + 星号回溯。'?' 匹配单个字符，'*' 匹配任意长度子串。
    int sp = 0, pp = 0, match = 0;
    int star = -1; // 记录最近一个 '*' 的位置
    int ns = (int)strlen(s), np = (int)strlen(p);
    while (sp < ns) {
        if (pp < np && (s[sp] == p[pp] || p[pp] == '?')) {
            sp++; pp++;
        } else if (pp < np && p[pp] == '*') {
            star = pp;
            match = sp;
            pp++;
        } else if (star != -1) {
            // 之前出现过 '*'，回退并让 '*' 多匹配一个字符
            pp = star + 1;
            match++;
            sp = match;
        } else {
            return false;
        }
    }
    // 尾部处理：跳过剩余的 '*'
    while (pp < np && p[pp] == '*') pp++;
    return pp == np;
}
