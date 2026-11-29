// 1130. Minimum Cost Tree From Leaf Values
package sol

func mctFromLeafValues(A []int) int {
    res := 0
    stack := []int{1 << 30} // 哨兵，对应 float('inf')
    for _, a := range A {
        for stack[len(stack)-1] <= a { // 栈顶 <= 当前元素则弹出
            mid := stack[len(stack)-1]
            stack = stack[:len(stack)-1]
            mn := stack[len(stack)-1]
            if a < mn {
                mn = a
            }
            res += mid * mn
        }
        stack = append(stack, a)
    }
    for len(stack) > 2 { // 剩余元素继续累加
        mid := stack[len(stack)-1]
        stack = stack[:len(stack)-1]
        res += mid * stack[len(stack)-1]
    }
    return res
}
