// 913. Cat and Mouse
#include "common.h"

// 忠实移植 Python 的递归 + 记忆化：mouse_win_map / cat_win_map 用可选值表示三态。
class Solution {
public:
    vector<vector<int>>* G;
    vector<int> mouse_visited, cat_visited;
    vector<vector<int>> mouse_win_map, cat_win_map;

    bool isMouseWin(int mouse, int cat) {
        if (mouse == 0) return true;
        if (mouse_win_map[mouse][cat] != -1) return mouse_win_map[mouse][cat];
        mouse_visited[mouse] = 1;
        for (int mouseMove : (*G)[mouse]) {
            if (mouseMove == 0 ||
                (find((*G)[cat].begin(), (*G)[cat].end(), mouseMove) == (*G)[cat].end() && mouseMove != cat)) {
                if (!mouse_visited[mouseMove]) {
                    bool flag = true;
                    for (int catMove : (*G)[cat]) {
                        if (catMove != 0 && !isMouseWin(mouseMove, catMove)) { flag = false; break; }
                    }
                    if (flag) {
                        mouse_visited[mouse] = 0;
                        mouse_win_map[mouse][cat] = 1;
                        return true;
                    }
                }
            }
        }
        mouse_visited[mouse] = 0;
        mouse_win_map[mouse][cat] = 0;
        return false;
    }

    bool isCatWin(int mouse, int cat) {
        if (mouse == 0) return false;
        if (cat_win_map[mouse][cat] != -1) return cat_win_map[mouse][cat];
        cat_visited[cat] = 1;
        for (int mouseMove : (*G)[mouse]) {
            if (mouseMove == 0 ||
                (find((*G)[cat].begin(), (*G)[cat].end(), mouseMove) == (*G)[cat].end() && mouseMove != cat)) {
                bool flag = true;
                for (int catMove : (*G)[cat]) {
                    if (catMove != 0 && !cat_visited[catMove] && !isCatWin(mouseMove, catMove)) { flag = false; break; }
                }
                if (!flag) {
                    cat_visited[cat] = 0;
                    cat_win_map[mouse][cat] = 0;
                    return false;
                }
            }
        }
        cat_visited[cat] = 0;
        cat_win_map[mouse][cat] = 1;
        return true;
    }

    int catMouseGame(vector<vector<int>>& graph) {
        G = &graph;
        int n = (int)graph.size();
        mouse_visited.assign(n, 0);
        cat_visited.assign(n, 0);
        mouse_win_map.assign(n, vector<int>(n, -1));
        cat_win_map.assign(n, vector<int>(n, -1));
        if (isMouseWin(1, 2)) return 1;
        else if (isCatWin(1, 2)) return 2;
        else return 0;
    }
};
