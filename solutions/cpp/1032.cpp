// 1032. Stream of Characters
#include "common.h"
class StreamChecker {
public:
    // 前向 Trie 节点，end 标记单词结尾（对应 Python 里的 '#'）
    struct Node {
        Node* nxt[26];
        bool end;
        Node() : end(false) { fill(nxt, nxt + 26, (Node*)nullptr); }
    };

    Node* root;
    vector<Node*> waiting;          // 当前正在匹配的节点集合

    StreamChecker(vector<string>& words) {
        root = new Node();
        for (auto& w : words) {     // 构建 Trie 树并插入所有单词
            Node* cur = root;
            for (char c : w) {
                int idx = c - 'a';
                if (cur->nxt[idx] == nullptr) cur->nxt[idx] = new Node();
                cur = cur->nxt[idx];
            }
            cur->end = true;
        }
    }

    bool query(char letter) {
        int idx = letter - 'a';
        // waiting = [node[letter] for node in waiting + [trie] if letter in node]
        vector<Node*> nw;
        for (Node* nd : waiting) {
            if (nd->nxt[idx] != nullptr) nw.push_back(nd->nxt[idx]);
        }
        if (root->nxt[idx] != nullptr) nw.push_back(root->nxt[idx]);
        waiting = nw;
        for (Node* nd : waiting) {   // any("#" in node)
            if (nd->end) return true;
        }
        return false;
    }

    ~StreamChecker() { clear(root); }

private:
    void clear(Node* nd) {
        if (nd == nullptr) return;
        for (int i = 0; i < 26; i++) clear(nd->nxt[i]);
        delete nd;
    }
};
