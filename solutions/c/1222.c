// 1222. Queens That Can Attack the King
#include "common.h"

// 判断 (r,c) 是否是某个皇后的位置（O(1) 查找靠下标编码的棋盘标记）
static int is_queen(int* board, int r, int c) { return board[r * 8 + c]; }

// dfs：从 (r,c) 出发沿方向 (dr,dc) 前进，遇到的第一个皇后即为可攻击者
static void dfs1222(int* board, int dr, int dc, int r, int c,
                    int** res, int* cnt) {
    // 确保在棋盘范围内
    while (0 <= r && r <= 7 && 0 <= c && c <= 7) {
        if (is_queen(board, r, c)) { // 检查当前位置是否是皇后的位置
            res[*cnt] = (int*)malloc(sizeof(int) * 2);
            res[*cnt][0] = r;
            res[*cnt][1] = c;
            (*cnt)++; // 添加结果并结束搜索
            break;
        }
        r += dr; // 向指定方向移动一行
        c += dc; // 向指定方向移动一列
    }
}

int** queensAttacktheKing(int** queens, int queensSize, int* queensColSize,
                          int* king, int kingSize,
                          int* returnSize, int** returnColumnSizes) {
    (void)queensColSize; (void)kingSize;
    int board[64] = {0};
    // 将所有皇后的坐标记入棋盘以便 O(1) 时间复杂度查找
    for (int i = 0; i < queensSize; i++) {
        board[queens[i][0] * 8 + queens[i][1]] = 1;
    }

    int** res = (int**)malloc(sizeof(int*) * 8);
    int cnt = 0;

    // 遍历 8 个可能的方向，从 king 的位置开始逐方向搜索
    static const int dirs[8][2] = {{-1,-1},{-1,0},{-1,1},{0,1},{1,1},{1,0},{1,-1},{0,-1}};
    for (int t = 0; t < 8; t++) {
        dfs1222(board, dirs[t][0], dirs[t][1], king[0], king[1], res, &cnt);
    }

    *returnSize = cnt;
    *returnColumnSizes = (int*)malloc(sizeof(int) * (cnt > 0 ? cnt : 1));
    for (int i = 0; i < cnt; i++) (*returnColumnSizes)[i] = 2;
    return res;
}
