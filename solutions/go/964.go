// 964. Least Operators to Express Number
package sol

// 计算用 x 的加减乘除表示目标值 y 的最小操作次数。
// 按 x 进制逐位处理：divmod 得到当前位 cur 与高位 y。
// k 表示当前层级（x 的幂）。pos/neg 分别记录到当前层为止、
// 该位取正/取负（进位）所需的最小操作数。
func leastOpsExpressTarget(x int, y int) int {
    pos, neg, k := 0, 0, 0
    for y != 0 {
        cur := y % x
        y /= x
        if k > 0 {
            npos := cur*k + pos
            if (cur+1)*k+neg < npos {
                npos = (cur + 1)*k + neg
            }
            nneg := (x-cur)*k + pos
            if (x-cur-1)*k+neg < nneg {
                nneg = (x - cur - 1)*k + neg
            }
            pos, neg = npos, nneg
        } else {
            // 初始层：x^0=1，每个 1 需 2 次操作
            pos = cur * 2
            neg = (x - cur) * 2
        }
        k++
    }
    best := pos
    if k+neg < best {
        best = k + neg
    }
    return best - 1
}
