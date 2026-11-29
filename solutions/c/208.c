// 208. Implement Trie (Prefix Tree)
#include "common.h"

// 标准字典树：每个节点 26 个子指针，last 标记单词结尾。
typedef struct TrieNode {
    struct TrieNode* children[26];
    bool last;
} TrieNode;

typedef TrieNode Trie;

static TrieNode* trieNodeNew() {
    TrieNode* node = (TrieNode*)calloc(1, sizeof(TrieNode));
    return node;
}

Trie* trieCreate() {
    return trieNodeNew();
}

// move: 沿 word 下行；mode==1 时创建缺失节点并标记结尾，否则按查找模式返回。
static bool trieMove(TrieNode* root, char* word, int mode) {
    TrieNode* cur = root;
    for (char* p = word; *p; p++) {
        int idx = *p - 'a';
        if (!cur->children[idx]) {
            if (mode != 1) return false;
            cur->children[idx] = trieNodeNew();
        }
        cur = cur->children[idx];
    }
    if (mode == 1) { cur->last = true; return true; }
    return mode == 3 || cur->last;
}

void trieInsert(Trie* obj, char* word) {
    trieMove(obj, word, 1);
}

bool trieSearch(Trie* obj, char* word) {
    return trieMove(obj, word, 2);
}

bool trieStartsWith(Trie* obj, char* prefix) {
    return trieMove(obj, prefix, 3);
}

void trieFree(Trie* obj) {
    if (!obj) return;
    for (int i = 0; i < 26; i++) trieFree(obj->children[i]);
    free(obj);
}
