// 212. Word Search II
#include "common.h"

// 数组式字典树：节点 0 为根，ch[26] 为子节点编号（-1 表示无），term 记录以该节点
// 结尾的单词下标（-1 表示不是任何单词结尾）。DFS 借助字典树在棋盘上探索所有单词。

typedef struct { int ch[26]; int term; } Node212;

static int g_m, g_n;
static char** g_board;
static char** g_words;
static char** g_visited;
static char** g_out;
static int g_outlen;
static bool* g_taken;
static Node212* g_trie;
static int g_tcnt;

static int newNode212(void) {
    Node212* nd = &g_trie[g_tcnt];
    for (int i = 0; i < 26; i++) nd->ch[i] = -1;
    nd->term = -1;
    return g_tcnt++;
}

static void explore(int i, int j, int cur, Node212* trie) {
    g_visited[i][j] = 1;
    int t = trie[cur].term;
    if (t >= 0 && !g_taken[t]) { g_out[g_outlen++] = g_words[t]; g_taken[t] = 1; }
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    for (int d = 0; d < 4; d++) {
        int x = i + dx[d], y = j + dy[d];
        if (x >= 0 && x < g_m && y >= 0 && y < g_n && !g_visited[x][y]) {
            int c = g_board[x][y] - 'a';
            if (c >= 0 && c < 26 && trie[cur].ch[c] != -1)
                explore(x, y, trie[cur].ch[c], trie);
        }
    }
    g_visited[i][j] = 0;
}

char** findWords(char** board, int boardSize, int* boardColSize, char** words, int wordsSize, int* returnSize) {
    g_m = boardSize;
    g_n = (boardSize > 0) ? boardColSize[0] : 0;
    g_board = board;
    g_words = words;
    g_outlen = 0;

    // 字典树容量：所有单词字符总数 + 1 个根
    int cap = 1;
    for (int i = 0; i < wordsSize; i++) cap += (int)strlen(words[i]);
    g_trie = (Node212*)malloc(sizeof(Node212) * cap);
    g_tcnt = 0;
    newNode212();  // 根节点

    for (int i = 0; i < wordsSize; i++) {
        int cur = 0;
        for (char* p = words[i]; *p; p++) {
            int c = *p - 'a';
            if (g_trie[cur].ch[c] == -1) g_trie[cur].ch[c] = newNode212();
            cur = g_trie[cur].ch[c];
        }
        g_trie[cur].term = i;
    }

    g_visited = (char**)malloc(sizeof(char*) * g_m);
    for (int i = 0; i < g_m; i++) {
        g_visited[i] = (char*)calloc(g_n, sizeof(char));
    }
    g_out = (char**)malloc(sizeof(char*) * (wordsSize > 0 ? wordsSize : 1));
    g_taken = (bool*)calloc(wordsSize > 0 ? wordsSize : 1, sizeof(bool));

    for (int i = 0; i < g_m; i++) {
        for (int j = 0; j < g_n; j++) {
            int c = board[i][j] - 'a';
            if (c >= 0 && c < 26 && g_trie[0].ch[c] != -1)
                explore(i, j, g_trie[0].ch[c], g_trie);
        }
    }

    *returnSize = g_outlen;
    return g_out;
}
