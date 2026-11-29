// 208. Implement Trie (Prefix Tree)
#include "common.h"

class TrieNode {
public:
    vector<TrieNode*> children = vector<TrieNode*>(26, nullptr);
    bool last = false;
};

class Trie {
    TrieNode* root;
    // move: 沿 word 下行；mode 1 插入、2 查找单词、3 查找前缀。
    bool move(string& word, int mode) {
        TrieNode* cur = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!cur->children[idx]) {
                if (mode != 1) return false;
                cur->children[idx] = new TrieNode();
            }
            cur = cur->children[idx];
        }
        if (mode == 1) { cur->last = true; return true; }
        return mode == 3 || cur->last;
    }
public:
    Trie() { root = new TrieNode(); }
    void insert(string word) { move(word, 1); }
    bool search(string word) { return move(word, 2); }
    bool startsWith(string prefix) { return move(prefix, 3); }
};
