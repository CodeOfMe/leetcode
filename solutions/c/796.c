// 796. Rotate String
#include "common.h"

// 枚举所有旋转 A[i:]+A[:i]，看是否等于 B。
bool rotateString(char* s, char* goal) {
    int n = (int)strlen(s);
    if (n != (int)strlen(goal)) return false;
    if (n == 0) return true;
    for (int i = 0; i < n; i++) {
        int ok = 1;
        for (int j = 0; j < n; j++) {
            if (s[(i + j) % n] != goal[j]) { ok = 0; break; }
        }
        if (ok) return true;
    }
    return false;
}
