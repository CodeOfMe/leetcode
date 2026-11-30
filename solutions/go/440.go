// 440. Kth Smallest in Lexicographical Order
package sol

// 字典序第 k 小：cur 从 1 开始，统计 [cur, cur+1) 字典序前缀下的节点数 steps，
// 若 steps <= k 则跳过整个前缀 (cur+=1)，否则进入下一层 (cur*=10)。
func findKthNumber(n int, k int) int {
    calSteps := func(n1, n2 int64) int64 {
        var steps int64 = 0
        for n1 <= int64(n) {
            hi := int64(n) + 1
            if n2 < hi {
                hi = n2
            }
            steps += hi - n1
            n1 *= 10
            n2 *= 10
        }
        return steps
    }
    var cur int64 = 1
    kk := int64(k) - 1
    for kk != 0 {
        steps := calSteps(cur, cur+1)
        if steps <= kk {
            cur++
            kk -= steps
        } else {
            cur *= 10
            kk--
        }
    }
    return int(cur)
}
