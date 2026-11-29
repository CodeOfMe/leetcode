// 529. Minesweeper
#include "common.h"
class Solution {
public:
    // 忠实移植 Python 的 explore 深度优先搜索。
    vector<vector<char>>* g_board;
    int g_m, g_n;
    vector<vector<bool>> g_visited;

    void explore(int i, int j) {
        g_visited[i][j] = true;
        if ((*g_board)[i][j] == 'M') {
            (*g_board)[i][j] = 'X';           // 地雷翻开
            return;
        }
        int di[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
        int dj[8] = {0, 0, -1, 1, -1, 1, 1, -1};
        int cnt = 0;
        vector<pair<int,int>> adj;
        for (int d = 0; d < 8; d++) {
            int ni = i + di[d], nj = j + dj[d];
            if (ni >= 0 && ni < g_m && nj >= 0 && nj < g_n) {
                if ((*g_board)[ni][nj] == 'M') cnt++;
                else if (!g_visited[ni][nj]) adj.push_back({ni, nj});
            }
        }
        if (cnt == 0) {
            (*g_board)[i][j] = 'B';
            for (auto& p : adj) explore(p.first, p.second);
        } else {
            (*g_board)[i][j] = (char)('0' + cnt);
        }
    }

    vector<vector<char>> updateBoard(vector<vector<char>>& board, vector<int>& click) {
        g_board = &board;
        g_m = board.size();
        g_n = g_m ? (int)board[0].size() : 0;
        g_visited.assign(g_m, vector<bool>(g_n, false));
        explore(click[0], click[1]);
        return board;
    }
};
