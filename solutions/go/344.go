// 344. Reverse String
package sol

// 原地反转字符串（字符切片）
func reverseString344(s []byte) {
    // 遍历前半部分，交换 i 与对称位置末尾元素
    n := len(s)
    for i := 0; i < n/2; i++ {
        s[i], s[n-i-1] = s[n-i-1], s[i]
    }
}
