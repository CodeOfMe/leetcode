// 241. Different Ways to Add Parentheses
package sol

import "strconv"

// calc 根据操作符执行加/减/乘运算
func calc(l int, op byte, r int) int {
    switch op {
    case '+':
        return l + r
    case '-':
        return l - r
    }
    return l * r
}

func diffWaysToCompute(input string) []int {
    // 如果输入是一个数字，直接返回该数字
    if n, err := strconv.Atoi(input); err == nil {
        return []int{n}
    }

    res := []int{}
    for i := 0; i < len(input); i++ {
        op := input[i]
        if op == '+' || op == '-' || op == '*' {
            // 分别递归计算左右子表达式的所有可能结果
            l := diffWaysToCompute(input[:i])
            r := diffWaysToCompute(input[i+1:])
            // 将当前运算符应用到所有组合的结果中
            for _, j := range l {
                for _, k := range r {
                    res = append(res, calc(j, op, k))
                }
            }
        }
    }
    return res
}
