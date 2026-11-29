// 388. Longest Absolute File Path
#include "common.h"

// 按换行切分，每行去前导制表符得 name，depth 为制表符个数。
// pathlen[d] 记录深度 d 的当前路径长度；是文件则更新 maxlen，是目录则累加下一层。
int lengthLongestPath(char* input) {
    int maxlen = 0;
    int pathlen[1024] = {0};  // pathlen[0] = 0
    char* p = input;
    while (*p) {
        // 定位当前行 [p, e)
        char* e = p;
        while (*e && *e != '\n') e++;
        // 统计前导制表符
        int depth = 0;
        char* q = p;
        while (*q == '\t') { depth++; q++; }
        // name = [q, e)，长度 nameLen
        int nameLen = (int)(e - q);
        int isFile = 0;
        for (char* k = q; k < e; k++) if (*k == '.') { isFile = 1; break; }
        if (isFile) {
            int cand = pathlen[depth] + nameLen;
            if (cand > maxlen) maxlen = cand;
        } else {
            pathlen[depth + 1] = pathlen[depth] + nameLen + 1;  // +1 是斜杠
        }
        p = (*e == '\n') ? e + 1 : e;
    }
    return maxlen;
}
