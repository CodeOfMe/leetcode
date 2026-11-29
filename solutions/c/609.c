// 609. Duplicate File in System
#include "common.h"

// 查找重复文件：用哈希表把相同内容的文件路径归到一起，返回长度>1的组。
// 用开放寻址线性探测哈希表存储 content -> 路径列表。

typedef struct Bucket {
    char* content;        // 文件内容（去掉尾部 ')'）
    char** paths;         // 该内容对应的完整路径数组
    int pathCount;
    int pathCap;
    int used;
} Bucket;

static unsigned long long hash_str(const char* s) {
    unsigned long long h = 1469598103934665603ULL;
    for (; *s; s++) { h ^= (unsigned char)(*s); h *= 1099511628211ULL; }
    return h;
}

#define HB 8192

char** findDuplicate(char** paths, int pathsSize, int* returnSize, int** returnColumnSizes) {
    Bucket table[HB];
    for (int i = 0; i < HB; i++) { table[i].used = 0; table[i].content = NULL; table[i].paths = NULL; table[i].pathCount = 0; table[i].pathCap = 0; }

    for (int p = 0; p < pathsSize; p++) {
        // 分割路径字符串：root 是根目录，其余是文件名(内容)
        char* root = paths[p];
        char* rest = strchr(paths[p], ' ');
        if (!rest) continue;
        *rest = '\0';
        rest++;

        // 逐个解析 file 段
        char* tok = rest;
        while (tok && *tok) {
            char* sp = strchr(tok, ' ');
            if (sp) *sp = '\0';
            // 拆分文件名和内容： name(content)
            char* paren = strchr(tok, '(');
            if (paren) {
                *paren = '\0';
                char* name = tok;
                char* content = paren + 1;
                size_t clen = strlen(content);
                if (clen > 0 && content[clen - 1] == ')') content[clen - 1] = '\0';

                // 在哈希表中定位 content 桶
                unsigned long long h = hash_str(content) % HB;
                while (table[h].used && strcmp(table[h].content, content) != 0)
                    h = (h + 1) % HB;
                if (!table[h].used) {
                    table[h].used = 1;
                    table[h].content = strdup(content);
                }
                // 追加 root + "/" + name
                size_t plen = strlen(root) + 1 + strlen(name) + 1;
                char* full = (char*)malloc(plen);
                snprintf(full, plen, "%s/%s", root, name);
                if (table[h].pathCount == table[h].pathCap) {
                    table[h].pathCap = table[h].pathCap ? table[h].pathCap * 2 : 4;
                    table[h].paths = (char**)realloc(table[h].paths, sizeof(char*) * table[h].pathCap);
                }
                table[h].paths[table[h].pathCount++] = full;
            }
            tok = sp ? sp + 1 : NULL;
        }
    }

    // 收集所有重复文件组（长度>1）
    char** res = NULL;
    int* colSizes = NULL;
    int cnt = 0;
    for (int i = 0; i < HB; i++) {
        if (table[i].used && table[i].pathCount > 1) {
            res = (char**)realloc(res, sizeof(char*) * (cnt + 1));
            colSizes = (int*)realloc(colSizes, sizeof(int) * (cnt + 1));
            res[cnt] = (char*)table[i].paths;   // 每组是一个 char* 数组
            colSizes[cnt] = table[i].pathCount;
            cnt++;
        }
    }
    *returnSize = cnt;
    *returnColumnSizes = colSizes;
    return res;
}
