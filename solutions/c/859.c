// 859. Buddy Strings
#include "common.h"

// 判断能否交换 A 中的两个字符使 A 与 B 相同
bool buddyStrings(char* A, char* B) {
    int n = (int)strlen(A);
    if (n != (int)strlen(B)) return false; // 长度不等无法通过交换相等
    bool seen[256];
    for (int i = 0; i < 256; i++) seen[i] = false;
    bool has_duplicate = false; // A 中是否存在重复字符
    int diffA[2], diffB[2], dc = 0;
    for (int i = 0; i < n; i++) {
        unsigned char c = (unsigned char)A[i];
        if (seen[c]) has_duplicate = true;
        seen[c] = true;
        if (A[i] != B[i]) {
            if (dc < 2) { diffA[dc] = (unsigned char)A[i]; diffB[dc] = (unsigned char)B[i]; }
            dc++;
        }
    }
    // 恰有两处不同且两对可互换，或完全相同且 A 有重复字符
    if (dc == 2) return diffA[0] == diffB[1] && diffA[1] == diffB[0];
    if (dc == 0) return has_duplicate;
    return false;
}
