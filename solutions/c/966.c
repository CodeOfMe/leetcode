// 966. 元音拼写检查器 (Vowel Spellchecker)
#include "common.h"

// 自定义 strdup，避免依赖 POSIX 扩展
static char* mystrdup(const char* s) {
    size_t n = strlen(s) + 1;
    char* p = (char*)malloc(n);
    memcpy(p, s, n);
    return p;
}

// 返回小写拷贝
static char* to_lower(const char* s) {
    char* p = mystrdup(s);
    for (char* q = p; *q; q++) {
        if (*q >= 'A' && *q <= 'Z') *q = *q - 'A' + 'a';
    }
    return p;
}

// 返回小写并把元音替换为 '*' 后的拷贝
static char* to_vowel(const char* s) {
    char* p = to_lower(s);
    for (char* q = p; *q; q++) {
        if (*q=='a'||*q=='e'||*q=='i'||*q=='o'||*q=='u') *q = '*';
    }
    return p;
}

// 简易字符串键值表，保留首个插入的值（first-write-wins）
static int kv_find(char** keys, char** vals, int size, const char* key) {
    for (int i = 0; i < size; i++) {
        if (strcmp(keys[i], key) == 0) return i;
    }
    return -1;
}
static void kv_put_first(char** keys, char** vals, int* size, const char* key, const char* val) {
    if (kv_find(keys, vals, *size, key) == -1) {
        keys[*size] = (char*)key;
        vals[*size] = (char*)val;
        (*size)++;
    }
}

char** spellchecker(char** wordlist, int wordlistSize, char** queries, int queriesSize, int* returnSize) {
    // 原始单词集合
    char** st = (char**)malloc(sizeof(char*) * wordlistSize);
    for (int i = 0; i < wordlistSize; i++) st[i] = wordlist[i];

    // cap: 小写 -> 原词；vow: 去元音 -> 原词
    char** capK = (char**)malloc(sizeof(char*) * wordlistSize);
    char** capV = (char**)malloc(sizeof(char*) * wordlistSize);
    char** vowK = (char**)malloc(sizeof(char*) * wordlistSize);
    char** vowV = (char**)malloc(sizeof(char*) * wordlistSize);
    int capSize = 0, vowSize = 0;

    for (int i = 0; i < wordlistSize; i++) {
        char* newC = to_lower(wordlist[i]);
        char* newW = to_vowel(wordlist[i]);
        kv_put_first(capK, capV, &capSize, newC, wordlist[i]);
        kv_put_first(vowK, vowV, &vowSize, newW, wordlist[i]);
    }

    char** res = (char**)malloc(sizeof(char*) * queriesSize);
    for (int i = 0; i < queriesSize; i++) {
        char* w = queries[i];
        // 精确匹配
        int hit = -1;
        for (int j = 0; j < wordlistSize; j++) {
            if (strcmp(st[j], w) == 0) { hit = j; break; }
        }
        if (hit != -1) { res[i] = w; continue; }
        // 大小写匹配
        char* low = to_lower(w);
        int ci = kv_find(capK, capV, capSize, low);
        if (ci != -1) { res[i] = capV[ci]; free(low); continue; }
        // 元音匹配
        char* vw = to_vowel(w);
        int vi = kv_find(vowK, vowV, vowSize, vw);
        if (vi != -1) res[i] = vowV[vi];
        else res[i] = "";
        free(low); free(vw);
    }
    *returnSize = queriesSize;
    free(st); free(capK); free(capV); free(vowK); free(vowV);
    return res;
}
