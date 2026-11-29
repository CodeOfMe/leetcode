// 828. Count Unique Characters of All Substrings of a Given String
package sol

func uniqueLetterString(s string) int {
    // 每个大写字母记录最近两次出现位置 (k, j)，初始化为 -1
    k := make([]int, 26)
    j := make([]int, 26)
    for c := 0; c < 26; c++ {
        k[c] = -1
        j[c] = -1
    }
    res := 0
    n := len(s)
    for i := 0; i < n; i++ {
        c := int(s[i] - 'A')
        // 当前字符对结果的全部贡献
        res += (i - j[c]) * (j[c] - k[c])
        k[c] = j[c]
        j[c] = i
    }
    // 收尾：把每个字母最后一次出现延伸到串尾
    for c := 0; c < 26; c++ {
        res += (n - j[c]) * (j[c] - k[c])
    }
    return res % 1000000007
}
