// 438. Find All Anagrams in a String
package sol

// 滑动窗口：维护窗口内字符计数，与 p 的计数比较，相等即找到一个异位词起点。
func findAnagrams(s string, p string) []int {
    out := []int{}
    n, m := len(s), len(p)
    var sCounter, pCounter [26]int
    // 初始窗口为 s[:m-1]
    for i := 0; i < m-1 && i < n; i++ {
        sCounter[s[i]-'a']++
    }
    for i := 0; i < m; i++ {
        pCounter[p[i]-'a']++
    }
    for i := m - 1; i < n; i++ {
        sCounter[s[i]-'a']++
        if sCounter == pCounter {
            out = append(out, i-m+1)
        }
        // 移除窗口最左字符，保持窗口大小不变
        sCounter[s[i-m+1]-'a']--
    }
    return out
}
