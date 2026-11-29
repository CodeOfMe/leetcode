// 211. Design Add and Search Words Data Structure
#include "common.h"

// 字典树节点，search 用"前沿节点集合"逐字符扩展，支持通配符 '.'。
typedef struct TrieNode {
    struct TrieNode* children[26];
    bool last;
} TrieNode;

typedef TrieNode WordDictionary;

static TrieNode* nodeNew() { return (TrieNode*)calloc(1, sizeof(TrieNode)); }

WordDictionary* wordDictionaryCreate() { return nodeNew(); }

void wordDictionaryAddWord(WordDictionary* obj, char* word) {
    TrieNode* cur = obj;
    for (char* p = word; *p; p++) {
        int idx = *p - 'a';
        if (!cur->children[idx]) cur->children[idx] = nodeNew();
        cur = cur->children[idx];
    }
    cur->last = true;
}

bool wordDictionarySearch(WordDictionary* obj, char* word) {
    // words 保存当前层候选节点集合
    TrieNode** words = (TrieNode**)malloc(sizeof(TrieNode*) * (26 * 1024));
    int len = 0;
    words[len++] = obj;
    for (char* p = word; *p; p++) {
        TrieNode** next = (TrieNode**)malloc(sizeof(TrieNode*) * (26 * 1024));
        int nlen = 0;
        if (*p == '.') {
            for (int i = 0; i < len; i++)
                for (int c = 0; c < 26; c++)
                    if (words[i]->children[c]) next[nlen++] = words[i]->children[c];
        } else {
            int idx = *p - 'a';
            for (int i = 0; i < len; i++)
                if (words[i]->children[idx]) next[nlen++] = words[i]->children[idx];
        }
        free(words);
        words = next;
        len = nlen;
    }
    bool found = false;
    for (int i = 0; i < len; i++)
        if (words[i]->last) { found = true; break; }
    free(words);
    return found;
}

void wordDictionaryFree(WordDictionary* obj) {
    if (!obj) return;
    for (int i = 0; i < 26; i++) wordDictionaryFree(obj->children[i]);
    free(obj);
}
