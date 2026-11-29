// 1105. Filling Bookcase Shelves
import java.util.*;
class Solution {
    public int minHeightShelves(int[][] books, int shelfWidth) {
        int n = books.length;
        int[] dp = new int[n + 1];
        Arrays.fill(dp, Integer.MAX_VALUE);
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            int maxWidth = shelfWidth; // 当前层剩余宽度
            int maxHeight = 0;         // 当前层最高书高
            // 从第 i 本书往回尝试放进当前层
            for (int j = i - 1; j >= 0 && maxWidth - books[j][0] >= 0; j--) {
                maxWidth -= books[j][0];
                maxHeight = Math.max(maxHeight, books[j][1]);
                dp[i] = Math.min(dp[i], dp[j] + maxHeight);
            }
        }
        return dp[n];
    }
}
