// 995. Minimum Number of K Consecutive Bit Flips
package sol

func minKBitFlips(a []int, k int) int {
    // 用队列 q 记录每个翻转区间的结束位置；队列长度奇偶决定当前位置是否被翻转。
    q := []int{}
    res := 0
    for i := 0; i < len(a); i++ {
        if len(q)%2 != 0 && a[i] == 1 || len(q)%2 == a[i] && a[i] == 0 {
            res++
            q = append(q, i+k-1)
        }
        if len(q) > 0 && q[0] == i {
            q = q[1:]
        }
        if len(q) > 0 && q[len(q)-1] >= len(a) {
            return -1
        }
    }
    return res
}
