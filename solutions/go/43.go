// 43. Multiply Strings
package sol

import "math/big"

func multiply(num1 string, num2 string) string {
    // Python 版用任意精度整数:把字符串转成整数相乘再转回字符串。
    // Go 用标准库 math/big 忠实还原这一思路(避免 i64 溢出)。
    a := new(big.Int)
    b := new(big.Int)
    a.SetString(num1, 10)
    b.SetString(num2, 10)
    return new(big.Int).Mul(a, b).String()
}
