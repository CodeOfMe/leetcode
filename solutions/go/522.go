// 522. Longest Uncommon Subsequence II
package sol

import "sort"

// 判断 s 是否为 t 的子序列
func isSubseq(s, t string) bool {
    i := 0
    ls := len(s)
    if ls == 0 {
        return true
    }
    for _, c := range t {
        if byte(c) == s[i] {
            i++
            if i == ls {
                return true
            }
        }
    }
    return false
}

// 按长度降序排序，优先检查较长的字符串；若某串只被自身包含，即为非公共子序列。
func findLUSlength(strs []string) int {
    arr := append([]string{}, strs...)
    sort.SliceStable(arr, func(i, j int) bool {
        return len(arr[i]) > len(arr[j]) // 长度降序
    })
    for _, s := range arr {
        cnt := 0
        for _, t := range strs {
            if isSubseq(s, t) {
                cnt++
            }
        }
        if cnt == 1 {
            return len(s) // 只有自身包含它
        }
    }
    return -1
}
