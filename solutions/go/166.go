// 166. Fraction to Recurring Decimal
package sol

import "strconv"

// fractionToDecimal 将分数转换为小数形式。用 int64 防止溢出（Python 用任意精度）。
func fractionToDecimal(numerator int, denominator int) string {
    n := int64(numerator)
    d := int64(denominator)

    var sb []byte
    // 根据符号决定是否需要负号（用异或判断，避免 n*d 溢出）
    if (n < 0) != (d < 0) {
        sb = append(sb, '-')
    }
    if n < 0 {
        n = -n
    }
    if d < 0 {
        d = -d
    }

    // 整数部分
    sb = append(sb, strconv.FormatInt(n/d, 10)...)
    n %= d
    if n == 0 {
        return string(sb)
    }

    // 小数部分
    sb = append(sb, '.')

    // 记录出现循环的余数及其在 sb 中的位置（对应 Python 的 dict）
    mp := map[int64]int{n: len(sb)}
    for n != 0 {
        n *= 10
        sb = append(sb, byte('0'+n/d))
        n %= d
        if pos, ok := mp[n]; ok {
            // 再次出现相同余数，进入循环：在 pos 处插入 '('，末尾加 ')'
            out := make([]byte, 0, len(sb)+2)
            out = append(out, sb[:pos]...)
            out = append(out, '(')
            out = append(out, sb[pos:]...)
            out = append(out, ')')
            return string(out)
        }
        mp[n] = len(sb)
    }
    return string(sb)
}
