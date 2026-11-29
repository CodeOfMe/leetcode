// 1233. Remove Sub-Folders from the Filesystem
#include "common.h"

// 用排序 + 二分查找模拟 Python 里的 set，alive[] 模拟集合的动态删除
typedef struct { char* s; int alive; } Entry1233;

static int cmpStr1233(const void* a, const void* b) {
    return strcmp(((Entry1233*)a)->s, ((Entry1233*)b)->s);
}

// 在排序后的 set 中查找前缀 prefix（长度为 len）对应条目的下标，找不到返回 -1
static int findPrefix(Entry1233* set, int n, const char* prefix, int len) {
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        const char* s = set[mid].s;
        int c = strncmp(s, prefix, len);
        if (c == 0) {
            // 前缀相同，比较长度决定大小
            if (s[len] == '\0') return mid;
            c = 1; // s 更长 => s > prefix
        }
        if (c < 0) lo = mid + 1; else hi = mid - 1;
    }
    return -1;
}

char** removeSubfolders(char** folder, int folderSize, int* returnSize) {
    Entry1233* set = (Entry1233*)malloc(sizeof(Entry1233) * folderSize);
    for (int i = 0; i < folderSize; i++) { set[i].s = folder[i]; set[i].alive = 1; }
    qsort(set, folderSize, sizeof(Entry1233), cmpStr1233);

    // 遍历每个文件夹，检查其某个父路径是否仍在集合中
    for (int i = 0; i < folderSize; i++) {
        char* f = set[i].s;
        if (!set[i].alive) continue;
        int flen = (int)strlen(f);
        int removed = 0;
        // 遇到 '/' 处形成一个前缀 f[0..j-1]；空串(j==0)跳过，整体(最后一个'/'之后)自然排除
        for (int j = 0; j < flen; j++) {
            if (f[j] != '/') continue;
            if (j == 0) continue; // 空前缀跳过
            int idx = findPrefix(set, folderSize, f, j);
            if (idx >= 0 && set[idx].alive) { removed = 1; break; }
        }
        if (removed) set[i].alive = 0; // st.discard(f)
    }

    int cnt = 0;
    for (int i = 0; i < folderSize; i++) if (set[i].alive) cnt++;
    char** res = (char**)malloc(sizeof(char*) * (cnt > 0 ? cnt : 1));
    int k = 0;
    for (int i = 0; i < folderSize; i++) if (set[i].alive) res[k++] = set[i].s;
    *returnSize = cnt;
    free(set);
    return res;
}
