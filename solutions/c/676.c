// 676. Implement Magic Dictionary
#include "common.h"

// 把每个字典单词的每个位置替换成 '_' 作为 key（用简单哈希表存 下标+变形串 -> 字符集）。
// 为便于 C 实现，这里用开放寻址哈希保存 (位置i, 变形字符串) 对应的字符集合（ bitmask）。
typedef struct {
    int idx[4096];          // 记录的位置 i（-1 表示空）
    char pat[4096][101];    // 变形后的字符串（用一个字符替换为 0）
    int mask[4096];         // 该位置出现过的字符集合，bit k 表示 'a'+k
} MagicDictionary;

static unsigned int md_hash(int i, const char* s) {
    unsigned int h = (unsigned int)i * 1315423911u;
    for (const char* p = s; *p; p++) h = h * 131 + (unsigned char)*p;
    return h % 4096;
}

MagicDictionary* magicDictionaryCreate() {
    MagicDictionary* obj = (MagicDictionary*)malloc(sizeof(MagicDictionary));
    for (int i = 0; i < 4096; i++) obj->idx[i] = -1;
    return obj;
}

static void md_insert(MagicDictionary* obj, int i, const char* s, char ch) {
    unsigned int p = md_hash(i, s);
    while (obj->idx[p] != -1 && !(obj->idx[p] == i && strcmp(obj->pat[p], s) == 0))
        p = (p + 1) % 4096;
    obj->idx[p] = i;
    strcpy(obj->pat[p], s);
    obj->mask[p] |= 1 << (ch - 'a');
}

void magicDictionaryBuildDict(MagicDictionary* obj, char** dictionary, int dictSize) {
    for (int w = 0; w < dictSize; w++) {
        char* word = dictionary[w];
        int L = (int)strlen(word);
        for (int i = 0; i < L; i++) {
            char save = word[i];
            word[i] = 0;                 // 用 '\0' 占位表达 '_'
            md_insert(obj, i, word, save);
            word[i] = save;
        }
    }
}

static bool md_query(MagicDictionary* obj, int i, const char* s, char ch) {
    unsigned int p = md_hash(i, s);
    while (obj->idx[p] != -1) {
        if (obj->idx[p] == i && strcmp(obj->pat[p], s) == 0) {
            int m = obj->mask[p];
            // 存在与 ch 不同的字符即可
            m &= ~(1 << (ch - 'a'));
            return m != 0;
        }
        p = (p + 1) % 4096;
    }
    return false;
}

bool magicDictionarySearch(MagicDictionary* obj, char* word) {
    int L = (int)strlen(word);
    for (int i = 0; i < L; i++) {
        char save = word[i];
        word[i] = 0;
        bool found = md_query(obj, i, word, save);
        word[i] = save;
        if (found) return true;
    }
    return false;
}

void magicDictionaryFree(MagicDictionary* obj) { free(obj); }
