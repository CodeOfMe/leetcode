// 290. Word Pattern
#include "common.h"

// 维护 word -> pattern 字符 的双射映射，忠实还原 Python 的字典逻辑
static int find_key(char** keys, int size, const char* w) {
    for (int i = 0; i < size; i++)
        if (strcmp(keys[i], w) == 0) return i;
    return -1;
}
static int has_val(char* vals, int size, char c) {
    for (int i = 0; i < size; i++)
        if (vals[i] == c) return 1;
    return 0;
}

bool wordPattern(char* pattern, char* s) {
    // 先按空格切分出单词（跳过连续空格产生的空串）
    char* words[1024];
    int wc = 0;
    char* tmp = (char*)malloc(strlen(s) + 1);
    strcpy(tmp, s);
    for (char* tok = strtok(tmp, " "); tok != NULL; tok = strtok(NULL, " "))
        words[wc++] = tok;

    // 单词数与模式长度必须相等
    if (wc != (int)strlen(pattern)) { free(tmp); return false; }

    char* keys[1024];
    char vals[1024];
    int dic = 0;
    int pi = 0;
    for (int w = 0; w < wc; w++) {
        char p0 = pattern[pi];
        int idx = find_key(keys, dic, words[w]);
        if (!has_val(vals, dic, p0) && idx == -1) {
            // 该模式字符未被映射且该单词未出现过：建立新映射
            keys[dic] = words[w];
            vals[dic] = p0;
            dic++;
        } else {
            // 模式字符已被映射或不匹配：返回 false
            if (idx == -1 || vals[idx] != p0) { free(tmp); return false; }
        }
        pi++; // 移除已处理的模式字符
    }
    free(tmp);
    return true;
}
