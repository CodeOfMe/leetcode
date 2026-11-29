// 600. Non-negative Integers without Consecutive Ones
package sol

import "strconv"

// findIntegers 计算二进制表示中不含连续两个 '1' 的整数个数
func findIntegers(num int) int {
    // 将十进制转换为二进制字符串（等价于 bin(num)[2:]）
    bits := strconv.FormatInt(int64(num), 2)
    sub := 0
    // 初始化两个数组用于存放以 '0' 和 '1' 开头的合法序列数量
    zero := make([]int, len(bits))
    one := make([]int, len(bits))
    for i := range zero {
        zero[i] = 1
        one[i] = 1
    }

    for i := 1; i < len(bits); i++ {
        // 根据前一个状态更新当前位置的状态数
        z := zero[i-1] + one[i-1]
        o := zero[i-1]
        zero[i] = z
        one[i] = o
    }

    for i := 1; i < len(bits); i++ {
        // 如果找到连续两个 '1'，停止循环
        if bits[i] == '1' && bits[i-1] == '1' {
            break
        }
        // 计算不包含连续 1 的子序列个数
        if bits[i] == '0' && bits[i-1] == '0' {
            sub += one[len(bits)-1-i] // Python 中的 one[-1-i]
        }
    }

    return zero[len(bits)-1] + one[len(bits)-1] - sub
}
