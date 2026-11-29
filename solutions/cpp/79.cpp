// 79. Word Search
#include "common.h"
class Solution {
    int m, n, o;
    vector<vector<char>>* board;
    string* word;
    vector<vector<bool>> visited;
    // 深度优先搜索：从 (i,j) 出发匹配 word[k]，visited 标记已访问坐标
    bool explore(int i, int j, int k) {
        const int dx[4] = {-1, 0, 1, 0};
        const int dy[4] = {0, -1, 0, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            if (k >= o) return true;
            if (0 <= x && x < m && 0 <= y && y < n &&
                (*board)[x][y] == (*word)[k] && !visited[x][y]) {
                visited[x][y] = true;
                if (explore(x, y, k + 1)) return true;
                visited[x][y] = false;   // 回溯
            }
        }
        return false;
    }
public:
    bool exist(vector<vector<char>>& board, string word) {
        this->board = &board;
        this->word = &word;
        m = (int)board.size();
        n = m ? (int)board[0].size() : 0;
        o = (int)word.size();
        if (o == 0) return true;
        visited.assign(m, vector<bool>(n, false));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (board[i][j] == word[0]) {
                    visited[i][j] = true;
                    if (explore(i, j, 1)) return true;
                    visited[i][j] = false;
                }
        return false;
    }
};
