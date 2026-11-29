// 909. Snakes and Ladders
#include "common.h"

class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = (int)board.size();
        int nn = n * n;
        // 构建从下往上蛇形展开的线性表示，arr[sq] 给出该格对应的棋盘值
        vector<int> arr(nn + 1, 0);
        for (int i = 0; i < n; i++) {
            int r = n - 1 - i;
            for (int j = 0; j < n; j++) {
                arr[i * n + 1 + j] = board[r][(i % 2) ? (n - 1 - j) : j];
            }
        }

        vector<int> q = {1};
        vector<char> seen(nn + 1, 0);
        int moves = 0;
        while (!q.empty()) {
            vector<int> nw;
            for (int sq : q) {
                if (sq == nn) return moves;
                for (int i = 1; i <= 6; i++) {
                    int nx = sq + i;
                    if (nx <= nn && !seen[nx]) {
                        seen[nx] = 1;
                        nw.push_back(arr[nx] == -1 ? nx : arr[nx]);
                    }
                }
            }
            q.swap(nw);
            moves++;
        }
        return -1;
    }
};
