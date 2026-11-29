// 1105. 填充书架
#include "common.h"
class Solution {
public:
    // 计算书籍堆叠所需的最小高度。
    // books: 每本书的宽度和高度；shelfWidth: 书架的最大容量（宽度）
    int minHeightShelves(vector<vector<int>>& books, int shelfWidth) {
        int n = (int)books.size();  // 获取书籍总数
        // 初始化动态规划数组，长度为书籍数量加一
        vector<int> dp(n + 1, INT_MAX);
        dp[0] = 0;  // 基础情况：没有书时高度为0

        for (int i = 1; i <= n; i++) {
            int maxWidth = shelfWidth;  // 当前书架剩余宽度初始化为shelfWidth
            int maxHeight = 0;          // 当前行最大高度初始化为0

            for (int j = i - 1; j >= 0 && maxWidth - books[j][0] >= 0; j--) {
                // 尝试将书籍从第j本放到当前堆叠中，更新剩余宽度和最大高度
                maxWidth -= books[j][0];
                maxHeight = max(maxHeight, books[j][1]);

                // 动态规划状态转移：更新dp[i]的值
                dp[i] = min(dp[i], dp[j] + maxHeight);
            }
        }

        return dp[n];  // 返回最终结果
    }
};
