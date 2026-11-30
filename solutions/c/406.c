// 406. Queue Reconstruction by Height
#include "common.h"

// 重建队列：按身高降序、k 升序排序后，逐个把人放到第 (k+1) 个空位（或与本人同高）
int** reconstructQueue(int** people, int peopleSize, int* peopleColSize,
                       int* returnSize, int** returnColumnSizes) {
    // 用 ah[i]==0 表示空位（身高为正整数），与 Python 里的 0 占位一致
    int* ah = (int*)malloc(sizeof(int) * peopleSize);
    int* ak = (int*)malloc(sizeof(int) * peopleSize);
    for (int i = 0; i < peopleSize; i++) { ah[i] = 0; ak[i] = 0; }

    // 首先按高度降序排序，如果高度相同则按 k 升序排序
    // 简单的插入排序，比较键为 (-h, k)
    int* idx = (int*)malloc(sizeof(int) * peopleSize);
    for (int i = 0; i < peopleSize; i++) idx[i] = i;
    for (int i = 1; i < peopleSize; i++) {
        int cur = idx[i];
        int j = i - 1;
        while (j >= 0) {
            int a = idx[j], b = cur;
            int ha = people[a][0], hb = people[b][0];
            int ka = people[a][1], kb = people[b][1];
            // a 应排在 b 之后当 (ha < hb) 或 (ha==hb 且 ka > kb)
            if (ha < hb || (ha == hb && ka > kb)) { idx[j + 1] = idx[j]; j--; }
            else break;
        }
        idx[j + 1] = cur;
    }

    for (int t = 0; t < peopleSize; t++) {
        int id = idx[t];
        int h = people[id][0], k = people[id][1];
        int cnt = 0;
        // 找到合适的位置插入当前人
        for (int i = 0; i < peopleSize; i++) {
            if (ah[i] == 0 || ah[i] == h) {
                cnt++;
                if (cnt == k + 1) { ah[i] = h; ak[i] = k; }
            }
        }
    }

    free(idx);

    int** res = (int*)malloc(sizeof(int*) * peopleSize);
    *returnColumnSizes = (int*)malloc(sizeof(int) * peopleSize);
    for (int i = 0; i < peopleSize; i++) {
        res[i] = (int*)malloc(sizeof(int) * 2);
        res[i][0] = ah[i];
        res[i][1] = ak[i];
        (*returnColumnSizes)[i] = 2;
    }
    free(ah); free(ak);
    *returnSize = peopleSize;
    return res;
}
