// 1105. Filling Bookcase Shelves
package sol

import "math"

// minHeightShelves 一维 DP：dp[i] 为前 i 本书的最小高度，枚举最后一行的起点。
func minHeightShelves(books [][]int, shelfWidth int) int {
    n := len(books)
    dp := make([]int, n+1)
    for i := range dp {
        dp[i] = math.MaxInt32
    }
    dp[0] = 0

    for i := 1; i <= n; i++ {
        maxWidth := shelfWidth
        maxHeight := 0
        // 从第 i-1 本往回收进当前行，直到宽度不足
        for j := i - 1; j >= 0 && maxWidth-books[j][0] >= 0; j-- {
            maxWidth -= books[j][0]
            if books[j][1] > maxHeight {
                maxHeight = books[j][1]
            }
            if dp[j]+maxHeight < dp[i] {
                dp[i] = dp[j] + maxHeight
            }
        }
    }
    return dp[n]
}
