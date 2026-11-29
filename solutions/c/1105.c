// 1105. Filling Bookcase Shelves
#include "common.h"

// dp[i] 表示放下前 i 本书所需的最小高度，枚举当前行的起点
int minHeightShelves(int** books, int booksSize, int* booksColSize, int shelfWidth) {
    (void)booksColSize;
    int n = booksSize;
    int* dp = (int*)malloc(sizeof(int) * (n + 1));
    dp[0] = 0;
    for (int i = 1; i <= n; i++) dp[i] = INT_MAX;

    for (int i = 1; i <= n; i++) {
        int max_width = shelfWidth;
        int max_height = 0;
        // 从第 j 本开始放到当前行，向左扩展
        for (int j = i - 1; j >= 0 && max_width - books[j][0] >= 0; j--) {
            max_width -= books[j][0];
            if (books[j][1] > max_height) max_height = books[j][1];
            int cand = dp[j] + max_height;
            if (cand < dp[i]) dp[i] = cand;
        }
    }
    int r = dp[n];
    free(dp);
    return r;
}
