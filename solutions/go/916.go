// 916. Word Subsets
package sol

func wordSubsets(A []string, B []string) []string {
    // 先求 B 中每个字母在所有单词里出现次数的最大值
    need := [26]int{}
    for _, b := range B {
        bc := [26]int{}
        for i := 0; i < len(b); i++ {
            bc[b[i]-'a']++
        }
        for k := 0; k < 26; k++ {
            if bc[k] > need[k] { need[k] = bc[k] }
        }
    }
    res := []string{}
    for _, a := range A {
        ac := [26]int{}
        for i := 0; i < len(a); i++ {
            ac[a[i]-'a']++
        }
        ok := true
        for k := 0; k < 26; k++ {
            if ac[k] < need[k] { ok = false; break }
        }
        if ok { res = append(res, a) }
    }
    return res
}
