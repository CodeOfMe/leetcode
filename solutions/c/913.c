// 913. Cat and Mouse
#include "common.h"

// 忠实移植 Python 的递归 + 记忆化搜索：
// mouse_win_map / cat_win_map 用 -1 表示未知，0 假，1 真。
static int** g_graph;
static int* g_col;
static int g_n;
static int g_mouse_visited[1000], g_cat_visited[1000];
static int g_mouse_win[1000][1000];
static int g_cat_win[1000][1000];

static int in_list(int v, int node) {
    for (int i = 0; i < g_col[node]; i++)
        if (g_graph[node][i] == v) return 1;
    return 0;
}

// 判断老鼠能否获胜
static int isMouseWin(int mouse, int cat) {
    if (mouse == 0) return 1;
    if (g_mouse_win[mouse][cat] != -1) return g_mouse_win[mouse][cat];
    g_mouse_visited[mouse] = 1;
    for (int mi = 0; mi < g_col[mouse]; mi++) {
        int mouseMove = g_graph[mouse][mi];
        if (mouseMove == 0 || (!in_list(mouseMove, cat) && mouseMove != cat)) {
            if (!g_mouse_visited[mouseMove]) {
                int flag = 1;
                for (int ci = 0; ci < g_col[cat]; ci++) {
                    int catMove = g_graph[cat][ci];
                    if (catMove != 0 && !isMouseWin(mouseMove, catMove)) { flag = 0; break; }
                }
                if (flag) {
                    g_mouse_visited[mouse] = 0;
                    g_mouse_win[mouse][cat] = 1;
                    return 1;
                }
            }
        }
    }
    g_mouse_visited[mouse] = 0;
    g_mouse_win[mouse][cat] = 0;
    return 0;
}

// 判断猫能否获胜
static int isCatWin(int mouse, int cat) {
    if (mouse == 0) return 0;
    if (g_cat_win[mouse][cat] != -1) return g_cat_win[mouse][cat];
    g_cat_visited[cat] = 1;
    for (int mi = 0; mi < g_col[mouse]; mi++) {
        int mouseMove = g_graph[mouse][mi];
        if (mouseMove == 0 || (!in_list(mouseMove, cat) && mouseMove != cat)) {
            int flag = 1;
            for (int ci = 0; ci < g_col[cat]; ci++) {
                int catMove = g_graph[cat][ci];
                if (catMove != 0 && !g_cat_visited[catMove] && !isCatWin(mouseMove, catMove)) { flag = 0; break; }
            }
            if (!flag) {
                g_cat_visited[cat] = 0;
                g_cat_win[mouse][cat] = 0;
                return 0;
            }
        }
    }
    g_cat_visited[cat] = 0;
    g_cat_win[mouse][cat] = 1;
    return 1;
}

int catMouseGame(int** graph, int graphSize, int* graphColSize) {
    g_graph = graph;
    g_col = graphColSize;
    g_n = graphSize;
    for (int i = 0; i < g_n; i++) {
        g_mouse_visited[i] = 0;
        g_cat_visited[i] = 0;
        for (int j = 0; j < g_n; j++) { g_mouse_win[i][j] = -1; g_cat_win[i][j] = -1; }
    }
    if (isMouseWin(1, 2)) return 1;
    else if (isCatWin(1, 2)) return 2;
    else return 0;
}
