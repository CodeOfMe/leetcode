// 405. Convert a Number to Hexadecimal
package sol

import "strings"

// 将给定的整数转换为16进制字符串
func toHex(num int) string {
    if num == 0 {
        return "0"
    }
    // 用于映射16进制字符
    mp := "0123456789abcdef"
    ans := ""
    // 用无符号 32 位表示，等价于补码，处理负数
    n32 := uint32(num)
    // 处理8次循环，int 型整数最多用8个16进制位表示
    for i := 0; i < 8; i++ {
        n := n32 & 15      // 取最低四位进行转换
        c := mp[n]         // 获取对应的十六进制字符
        ans = string(c) + ans // 将当前字符加入结果字符串的开头
        n32 >>= 4          // 向右移动4位，处理下一位
    }
    return strings.TrimLeft(ans, "0") // 移除前导零
}
