// 212. Word Search II
#include "common.h"

class Solution {
    struct Node {
        int ch[26];
        int term;
        Node() : term(-1) { for (int i = 0; i < 26; i++) ch[i] = -1; }
    };
    vector<Node> trie;
    int m, n;
    vector<vector<char>>* board;
    vector<string>* words;
    vector<vector<int>> visited;
    vector<string> res;
    unordered_set<string> res_set;

    void explore(int i, int j, int cur) {
        visited[i][j] = 1;
        int t = trie[cur].term;
        if (t >= 0) {
            const string& w = (*words)[t];
            if (!res_set.count(w)) { res.push_back(w); res_set.insert(w); }
        }
        const int dx[4] = {-1, 1, 0, 0};
        const int dy[4] = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            if (x >= 0 && x < m && y >= 0 && y < n && !visited[x][y]) {
                int c = (*board)[x][y] - 'a';
                if (c >= 0 && c < 26 && trie[cur].ch[c] != -1) explore(x, y, trie[cur].ch[c]);
            }
        }
        visited[i][j] = 0;
    }

    int newNode() { trie.emplace_back(); return (int)trie.size() - 1; }

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        m = board.size();
        n = m ? (int)board[0].size() : 0;
        this->board = &board;
        this->words = &words;
        // 构建字典树，节点 0 为根
        newNode();
        for (int wi = 0; wi < (int)words.size(); wi++) {
            int cur = 0;
            for (char ch : words[wi]) {
                int c = ch - 'a';
                if (trie[cur].ch[c] == -1) trie[cur].ch[c] = newNode();
                cur = trie[cur].ch[c];
            }
            trie[cur].term = wi;
        }
        visited.assign(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                int c = board[i][j] - 'a';
                if (c >= 0 && c < 26 && trie[0].ch[c] != -1) explore(i, j, trie[0].ch[c]);
            }
        return res;
    }
};
