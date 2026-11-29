// 211. Design Add and Search Words Data Structure
#include "common.h"

struct TrieNode {
    vector<TrieNode*> children = vector<TrieNode*>(26, nullptr);
    bool last = false;
};

class WordDictionary {
    TrieNode* root;
public:
    WordDictionary() { root = new TrieNode(); }

    void addWord(string word) {
        TrieNode* cur = root;
        for (char c : word) {
            int idx = c - 'a';
            if (!cur->children[idx]) cur->children[idx] = new TrieNode();
            cur = cur->children[idx];
        }
        cur->last = true;
    }

    bool search(string word) {
        // words 保存当前层候选节点集合，逐字符扩展。
        vector<TrieNode*> words{root};
        for (char c : word) {
            vector<TrieNode*> next;
            if (c == '.') {
                for (auto node : words)
                    for (int i = 0; i < 26; i++)
                        if (node->children[i]) next.push_back(node->children[i]);
            } else {
                int idx = c - 'a';
                for (auto node : words)
                    if (node->children[idx]) next.push_back(node->children[idx]);
            }
            words = next;
        }
        for (auto node : words) if (node->last) return true;
        return false;
    }
};
