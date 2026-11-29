// 1137. The N-th Tribonacci Number
package sol

func tribonacci(n int) int {
    t0, t1, t2 := 0, 1, 1 // 前三个 tribonacci 数
    for i := 0; i < n; i++ {
        t0, t1, t2 = t1, t2, t0+t1+t2
    }
    return t0
}
