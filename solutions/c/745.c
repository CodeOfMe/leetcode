// 745. Prefix and Suffix Search
#include "common.h"

// 为每个单词记录它所有前缀与后缀对应的单词集合，以及单词到索引的映射。
// f(prefix,suffix) 取前缀集合与后缀集合的交集，返回其中最大的索引（无则 -1）。
#define WF_MAXW 200      // 单词数上限
#define WF_MAXP 2000     // 前缀/后缀条目上限
#define WF_LEN  10       // 单词最长长度

typedef struct {
    char* words[WF_MAXW];   // 原始单词 -> 索引即下标
    int   nwords;
    // 前缀表：pref_keys[i] 对应单词集合（用单词下标位掩码表示）
    char* pref_keys[WF_MAXP]; long long pref_mask[WF_MAXP]; int npref;
    char* suf_keys[WF_MAXP];  long long suf_mask[WF_MAXP];  int nsuf;
} WordFilter;

static long long find_or_add(char** keys, long long* masks, int* cnt, const char* key, int word_idx) {
    for (int i = 0; i < *cnt; i++) {
        if (strcmp(keys[i], key) == 0) { masks[i] |= (1LL << word_idx); return masks[i]; }
    }
    keys[*cnt] = strdup(key);
    masks[*cnt] = (1LL << word_idx);
    (*cnt)++;
    return masks[*cnt - 1];
}

WordFilter* wordFilterCreate(char** words, int wordsSize) {
    WordFilter* obj = (WordFilter*)malloc(sizeof(WordFilter));
    obj->nwords = 0; obj->npref = 0; obj->nsuf = 0;
    for (int i = 0; i < wordsSize; i++) {
        obj->words[i] = strdup(words[i]);
        int len = (int)strlen(words[i]);
        obj->nwords = i + 1;
        char buf[WF_LEN + 1];
        // 空前缀/后缀
        buf[0] = '\0';
        find_or_add(obj->pref_keys, obj->pref_mask, &obj->npref, buf, i);
        find_or_add(obj->suf_keys, obj->suf_mask, &obj->nsuf, buf, i);
        for (int k = 1; k <= len; k++) {
            // 前缀 words[i][0..k)
            memcpy(buf, words[i], k); buf[k] = '\0';
            find_or_add(obj->pref_keys, obj->pref_mask, &obj->npref, buf, i);
            // 后缀 words[i][len-k..len)
            memcpy(buf, words[i] + (len - k), k); buf[k] = '\0';
            find_or_add(obj->suf_keys, obj->suf_mask, &obj->nsuf, buf, i);
        }
    }
    return obj;
}

int wordFilterF(WordFilter* obj, char* prefix, char* suffix) {
    long long pm = 0, sm = 0; int found = 0;
    for (int i = 0; i < obj->npref; i++)
        if (strcmp(obj->pref_keys[i], prefix) == 0) { pm = obj->pref_mask[i]; found = 1; break; }
    if (!found) return -1;
    for (int i = 0; i < obj->nsuf; i++)
        if (strcmp(obj->suf_keys[i], suffix) == 0) { sm = obj->suf_mask[i]; found = 1; break; }
    if (!found) return -1;
    long long inter = pm & sm;
    if (inter == 0) return -1;
    int best = -1;
    for (int b = 0; b < obj->nwords; b++)
        if (inter & (1LL << b)) best = b; // 取最大下标
    return best;
}

void wordFilterFree(WordFilter* obj) {
    for (int i = 0; i < obj->nwords; i++) free(obj->words[i]);
    for (int i = 0; i < obj->npref; i++) free(obj->pref_keys[i]);
    for (int i = 0; i < obj->nsuf; i++) free(obj->suf_keys[i]);
    free(obj);
}
