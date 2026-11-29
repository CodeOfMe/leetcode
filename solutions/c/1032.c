// 1032. Stream of Characters
#include "common.h"

// 前向 Trie 节点：26 叉子指针，end 标记单词结尾（对应 Python 里的 '#'）
typedef struct TrieNode {
    struct TrieNode* next[26];
    bool end;
} TrieNode;

// waiting 保存当前正在匹配的节点集合（模拟 NFA，和 Python 版一致）
typedef struct {
    TrieNode* root;
    TrieNode** waiting;
    int wlen;
} StreamChecker;

static TrieNode* trieNewNode(void) {
    return (TrieNode*)calloc(1, sizeof(TrieNode));
}

StreamChecker* streamCheckerCreate(char** words, int wordsSize) {
    StreamChecker* obj = (StreamChecker*)malloc(sizeof(StreamChecker));
    obj->root = trieNewNode();
    obj->waiting = NULL;
    obj->wlen = 0;
    // 构建 Trie 树并插入所有单词
    for (int i = 0; i < wordsSize; i++) {
        TrieNode* cur = obj->root;
        for (char* p = words[i]; *p != '\0'; p++) {
            int idx = *p - 'a';
            if (cur->next[idx] == NULL) cur->next[idx] = trieNewNode();
            cur = cur->next[idx];
        }
        cur->end = true;
    }
    return obj;
}

bool streamCheckerQuery(StreamChecker* obj, char letter) {
    int idx = letter - 'a';
    // waiting = [node[letter] for node in waiting + [trie] if letter in node]
    TrieNode** nw = (TrieNode**)malloc(sizeof(TrieNode*) * (obj->wlen + 1));
    int cnt = 0;
    for (int i = 0; i < obj->wlen; i++) {
        if (obj->waiting[i]->next[idx] != NULL) nw[cnt++] = obj->waiting[i]->next[idx];
    }
    if (obj->root->next[idx] != NULL) nw[cnt++] = obj->root->next[idx];
    free(obj->waiting);
    obj->waiting = nw;
    obj->wlen = cnt;
    // return any("#" in node for node in waiting)
    for (int i = 0; i < cnt; i++) {
        if (nw[i]->end) return true;
    }
    return false;
}

static void trieFree(TrieNode* nd) {
    if (nd == NULL) return;
    for (int i = 0; i < 26; i++) trieFree(nd->next[i]);
    free(nd);
}

void streamCheckerFree(StreamChecker* obj) {
    trieFree(obj->root);
    free(obj->waiting);
    free(obj);
}
