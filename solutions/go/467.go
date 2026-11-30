// 467. Unique Substrings in Wraparound String
package sol

// 统计每个字符作为结尾的最长缠绕子串长度，最后求和。
// Python 的 (ord(j)-ord(i)) % 26 == 1 对负数取模非负，等价于 diff==1 或 diff==-25（z->a）。
func findSubstringInWraproundString(p string) int {
    res := make([]int, 26)
    // 初始化：出现过的字符至少为 1（对应 Python 的 {i:1 for i in p}）
    for i := 0; i < len(p); i++ {
        res[p[i]-'a'] = 1
    }

    l := 1
    for i := 0; i+1 < len(p); i++ {
        diff := int(p[i+1]) - int(p[i])
        // 判断是否构成缠绕序列，并更新当前子串长度
        if diff == 1 || diff == -25 {
            l = l + 1
        } else {
            l = 1
        }
        // 更新结果数组中每个字符的最大子串长度
        idx := p[i+1] - 'a'
        if l > res[idx] {
            res[idx] = l
        }
    }

    sum := 0
    for _, v := range res {
        sum += v
    }
    return sum
}
