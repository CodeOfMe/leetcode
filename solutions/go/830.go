// 830. Positions of Large Groups
package sol

func largeGroupPositions(s string) [][]int {
    res := [][]int{}
    l, r := 0, 0
    for i := 1; i < len(s); i++ {
        if s[i] == s[i-1] {
            r++
        } else if r-l >= 2 { // 此处 s[i]!=s[i-1] 必然成立
            res = append(res, []int{l, r})
        }
        if s[i] != s[i-1] { // 重置左右指针
            l, r = i, i
        }
    }
    return res
}
