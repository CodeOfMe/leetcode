// 975. Odd Even Jump
package sol

import "sort"

func oddEvenJumps(A []int) int {
    n := len(A)
    nextHigher := make([]int, n)
    nextLower := make([]int, n)

    // build: 按 sign 排序后单调栈求下一个索引
    build := func(sign int, out []int) {
        order := make([]int, n)
        for i := range order {
            order[i] = i
        }
        sort.SliceStable(order, func(x, y int) bool {
            i, j := order[x], order[y]
            if A[i] != A[j] {
                if sign == 1 {
                    return A[i] < A[j]
                }
                return A[i] > A[j]
            }
            return i < j
        })
        stack := []int{}
        for _, i := range order {
            for len(stack) > 0 && stack[len(stack)-1] < i {
                out[stack[len(stack)-1]] = i
                stack = stack[:len(stack)-1]
            }
            stack = append(stack, i)
        }
    }
    build(1, nextHigher)
    build(-1, nextLower)

    // 反向 DP：higher/lower 表示奇/偶跳能否从该位置到达终点
    higher := make([]int, n)
    lower := make([]int, n)
    higher[n-1] = 1
    lower[n-1] = 1
    total := 1
    for i := n - 2; i >= 0; i-- {
        higher[i] = lower[nextHigher[i]]
        lower[i] = higher[nextLower[i]]
        total += higher[i]
    }
    return total
}
