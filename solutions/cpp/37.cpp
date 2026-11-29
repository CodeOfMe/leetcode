// 37. Sudoku Solver
#include "common.h"
class Solution {
public:
    // 行、列、宫集合 + 待填位置队列，DFS 回溯求解
    void solveSudoku(vector<vector<char>>& board) {
        unordered_set<char> rows[9], cols[9], triples[9];
        deque<pair<int,int>> visit;

        for (int r = 0; r < 9; r++) {
            for (int c = 0; c < 9; c++) {
                if (board[r][c] != '.') {
                    rows[r].insert(board[r][c]);
                    cols[c].insert(board[r][c]);
                    triples[(r / 3) * 3 + (c / 3)].insert(board[r][c]);
                } else {
                    visit.push_back({r, c});
                }
            }
        }

        function<bool()> dfs = [&]() -> bool {
            if (visit.empty()) return true;

            auto [r, c] = visit.front();
            int t = (r / 3) * 3 + (c / 3);

            for (char dig = '1'; dig <= '9'; dig++) {
                if (!rows[r].count(dig) && !cols[c].count(dig) && !triples[t].count(dig)) {
                    board[r][c] = dig;
                    rows[r].insert(dig);
                    cols[c].insert(dig);
                    triples[t].insert(dig);

                    visit.pop_front();

                    if (dfs()) return true;

                    board[r][c] = '.'; // 回溯
                    rows[r].erase(dig);
                    cols[c].erase(dig);
                    triples[t].erase(dig);

                    visit.push_front({r, c});
                }
            }
            return false;
        };

        dfs();
    }
};
