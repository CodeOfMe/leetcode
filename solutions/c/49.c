// 49. Group Anagrams
#include "common.h"

// 对字符串按字符排序作为分组键，与原 Python 用 ''.join(sorted(s)) 一致。
static int cmp_char(const void* a, const void* b) { return (*(char*)a) - (*(char*)b); }

char** groupAnagrams(char** strs, int strsSize, int* returnSize, int** returnColumnSizes) {
    // 键为排序后的字符串；相同键的字符串归为一组。
    char** keys = (char**)malloc(sizeof(char*) * (strsSize > 0 ? strsSize : 1));
    for (int i = 0; i < strsSize; i++) {
        int len = (int)strlen(strs[i]);
        keys[i] = (char*)malloc(len + 1);
        strcpy(keys[i], strs[i]);
        qsort(keys[i], len, sizeof(char), cmp_char);
    }
    int* visited = (int*)calloc(strsSize > 0 ? strsSize : 1, sizeof(int));
    char*** out = (char***)malloc(sizeof(char**) * (strsSize > 0 ? strsSize : 1));
    int* sizes = (int*)malloc(sizeof(int) * (strsSize > 0 ? strsSize : 1));
    int cnt = 0;
    for (int i = 0; i < strsSize; i++) {
        if (visited[i]) continue;
        visited[i] = 1;
        int* idxs = (int*)malloc(sizeof(int) * strsSize);
        int c = 0;
        idxs[c++] = i;
        for (int j = i + 1; j < strsSize; j++) {
            if (!visited[j] && strcmp(keys[i], keys[j]) == 0) {
                visited[j] = 1;
                idxs[c++] = j;
            }
        }
        char** grp = (char**)malloc(sizeof(char*) * c);
        for (int k = 0; k < c; k++) grp[k] = strs[idxs[k]];
        free(idxs);
        out[cnt] = grp;
        sizes[cnt] = c;
        cnt++;
    }
    for (int i = 0; i < strsSize; i++) free(keys[i]);
    free(keys);
    free(visited);
    *returnSize = cnt;
    *returnColumnSizes = (int*)malloc(sizeof(int) * cnt);
    for (int i = 0; i < cnt; i++) (*returnColumnSizes)[i] = sizes[i];
    free(sizes);
    return (char**)out;
}
