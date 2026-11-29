// 1160. Find Words That Can Be Formed with Characters
package sol

func countCharacters(words []string, chars string) int {
    cc := [26]int{}
    for i := 0; i < len(chars); i++ {
        cc[chars[i]-'a']++
    }
    total := 0
    for _, w := range words {
        wc := [26]int{}
        for i := 0; i < len(w); i++ {
            wc[w[i]-'a']++
        }
        ok := true
        for k := 0; k < 26; k++ {
            if wc[k] > cc[k] {
                ok = false
                break
            }
        }
        if ok {
            total += len(w)
        }
    }
    return total
}
