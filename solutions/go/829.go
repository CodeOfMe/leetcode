// 829. Consecutive Numbers Sum
package sol

func consecutiveNumbersSum(n int) int {
    cnt := 0
    for d := 1; ; d++ {
        diff := d * (d - 1) / 2 // 前 d 项增量之和
        nd := n - diff          // 剩余需均分给 d 项的部分
        if nd <= 0 {
            break
        }
        if nd%d == 0 {
            cnt++
        }
    }
    return cnt
}
