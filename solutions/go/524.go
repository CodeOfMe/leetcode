// 524. Longest Word in Dictionary through Deleting
package sol

import "sort"

// 在字典 d 中找出能由 s 删除若干字符得到的最长单词；长度相同则取字典序最小。
func findLongestWord(s string, d []string) string {
    // 按 (长度降序, 字典序升序) 排序
    sort.SliceStable(d, func(i, j int) bool {
        if len(d[i]) != len(d[j]) {
            return len(d[i]) > len(d[j])
        }
        return d[i] < d[j]
    })
    // 依次检查，第一个是 s 的子序列的即为答案
    for _, w := range d {
        i := 0
        for _, c := range s {
            if i < len(w) && byte(c) == w[i] {
                i++
            }
        }
        if i == len(w) {
            return w
        }
    }
    return ""
}
