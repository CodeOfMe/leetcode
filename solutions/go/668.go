// 668. Kth Smallest Number in Multiplication Table
package sol

// kthNumber 二分查找确定乘法表中第 k 小的数
func kthNumber(m int, n int, k int) int {
    l, r := 1, m*n
    for l < r {
        mid := (l + r) / 2
        // 统计 mid 在乘法表中不超过它的个数
        cnt := 0
        for i := 1; i <= m; i++ {
            t := mid / i
            if t > n {
                t = n
            }
            cnt += t
        }
        if cnt < k {
            l = mid + 1 // 总数不足 k，mid 太小
        } else {
            r = mid // 否则收缩右边界
        }
    }
    return l
}
