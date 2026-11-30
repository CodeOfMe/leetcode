// 940. Distinct Subsequences II
package sol

func distinctSubseqII(s string) int {
    const MOD = 1000000007
    var res int64 = 0
    end := map[byte]int64{}   // 记录每个字符上次出现时的结果
    for i := 0; i < len(s); i++ {
        c := s[i]
        var e int64 = end[c]
        newRes := (res*2+1-e) % MOD
        if newRes < 0 {
            newRes += MOD   // 对齐 Python 的非负取模
        }
        newEnd := res + 1
        res = newRes
        end[c] = newEnd
    }
    return int(res % MOD)
}
