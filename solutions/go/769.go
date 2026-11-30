// 769. Max Chunks To Make Sorted
package sol

// 遍历维护已遍历最大值 maxSeen 与计数 totalSeen，
// 当 maxSeen == totalSeen-1 时说明左侧正好是 0..maxSeen，可切一个有序块。
func maxChunksToSorted(arr []int) int {
    maxSeen, totalSeen, resCount := 0, 0, 0
    for _, num := range arr {
        if num > maxSeen {
            maxSeen = num // 更新已遍历中的最大值
        }
        totalSeen++ // 已遍历元素计数
        if maxSeen == totalSeen-1 { // 可以分割一个有序块
            resCount++
        }
    }
    return resCount // 可分块的数量
}
