// 519. Random Flip Matrix
#include "common.h"

// 在 n_rows x n_cols 的矩阵中随机返回一个未使用的位置，reset 清空已用集合。
// 忠实还原 Python：反复随机取 (r,c)，直到该位置未被使用（拒绝采样）。
// 已用位置用开放寻址哈希集合存储，键编码为 r*cols + c。

#define RS 8192
typedef struct {
    int rows, cols;
    int key[RS];   // 已用位置编码，-1 表示空槽
} Solution;

static unsigned int rs_hash(int k) { return (unsigned int)(k + 1) % RS; }

Solution* shuffleCreate(int n_rows, int n_cols) {
    Solution* obj = (Solution*)malloc(sizeof(Solution));
    obj->rows = n_rows;
    obj->cols = n_cols;
    for (int i = 0; i < RS; i++) obj->key[i] = -1;
    return obj;
}

int* shuffleFlip(Solution* obj, int* returnSize) {
    int* res = (int*)malloc(sizeof(int) * 2);
    *returnSize = 2;
    while (1) {
        int r = rand() % obj->rows;   // 随机行号（0-based）
        int c = rand() % obj->cols;   // 随机列号（0-based）
        int code = r * obj->cols + c;
        unsigned int p = rs_hash(code);
        int found = 0;
        while (obj->key[p] != -1) {
            if (obj->key[p] == code) { found = 1; break; }
            p = (p + 1) % RS;
        }
        if (!found) {
            obj->key[p] = code;       // 标记为已用
            res[0] = r; res[1] = c;
            return res;
        }
    }
}

void shuffleReset(Solution* obj) {
    for (int i = 0; i < RS; i++) obj->key[i] = -1;   // 清空已用集合
}

void shuffleFree(Solution* obj) {
    free(obj);
}
