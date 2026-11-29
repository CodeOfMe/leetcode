// 519. Random Flip Matrix
#include "common.h"

class Solution {
    // 在 n_rows x n_cols 的矩阵中随机返回一个未使用的位置，reset 清空已用集合。
    // 忠实还原 Python：反复随机取 (r,c)，直到该位置未被使用（拒绝采样）。
    int rows, cols;
    unordered_set<int> used;   // 已用位置编码为 r*cols + c
public:
    Solution(int n_rows, int n_cols) : rows(n_rows), cols(n_cols) {}

    vector<int> flip() {
        while (true) {
            int r = rand() % rows;   // 随机行号（0-based）
            int c = rand() % cols;   // 随机列号（0-based）
            int code = r * cols + c;
            if (!used.count(code)) {
                used.insert(code);   // 标记为已用
                return {r, c};
            }
        }
    }

    void reset() {
        used.clear();   // 清空已用集合
    }
};
