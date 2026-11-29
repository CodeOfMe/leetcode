// 12. Integer to Roman
package sol

import "strings"

// 按 Python 题解思路：逐位（千/百/十/个）拼接，用「末两位」判断处理特殊组合
func intToRoman(num int) string {
    var sb strings.Builder
    rep := func(c byte, k int) {
        for i := 0; i < k; i++ {
            sb.WriteByte(c)
        }
    }
    tailIs := func(eq string) bool {
        s := sb.String()
        return len(s) >= 2 && s[len(s)-2:] == eq
    }

    rep('M', num/1000) // 千位
    if num%1000 >= 900 {
        sb.WriteString("CM")
    } else {
        rep('D', (num%1000)/500)
    }
    if num%500 >= 400 && !tailIs("CM") {
        sb.WriteString("CD")
    } else {
        rep('C', (num%500)/100)
    }
    if num%100 >= 90 {
        sb.WriteString("XC")
    } else {
        rep('L', (num%100)/50)
    }
    if num%50 >= 40 && !tailIs("XC") {
        sb.WriteString("XL")
    } else {
        rep('X', (num%50)/10)
    }
    if num%10 >= 9 {
        sb.WriteString("IX")
    } else {
        rep('V', (num%10)/5)
    }
    if num%5 >= 4 && !tailIs("IX") {
        sb.WriteString("IV")
    } else {
        rep('I', num%5)
    }
    return sb.String()
}
