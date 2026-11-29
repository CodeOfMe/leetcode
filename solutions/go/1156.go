// 1156. Swap For Longest Repeated Character Substring
package sol

func maxRepOpt1(text string) int {
    count := map[byte]int{}
    for i := 0; i < len(text); i++ {
        count[text[i]]++
    }
    // 分组 (字符, 连续长度)
    var gc []byte
    var gk []int
    for i := 0; i < len(text); {
        j := i
        for j < len(text) && text[j] == text[i] {
            j++
        }
        gc = append(gc, text[i])
        gk = append(gk, j-i)
        i = j
    }
    res := 0
    for i := range gc {
        v := gk[i] + 1
        if v > count[gc[i]] {
            v = count[gc[i]]
        }
        if v > res {
            res = v
        }
    }
    for i := 1; i+1 < len(gc); i++ {
        if gc[i-1] == gc[i+1] && gk[i] == 1 {
            v := gk[i-1] + gk[i+1] + 1
            if v > count[gc[i+1]] {
                v = count[gc[i+1]]
            }
            if v > res {
                res = v
            }
        }
    }
    return res
}
