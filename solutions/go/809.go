// 809. Expressive Words
package sol

func expressiveWords(S string, words []string) int {
    if len(S) == 0 {
        return 0
    }
    type run struct {
        ch byte
        n  int
    }
    var guide []run
    for i, j := 0, 0; i < len(S); {
        for j+1 < len(S) && S[j+1] == S[j] {
            j++
        }
        guide = append(guide, run{S[i], j - i + 1})
        i = j + 1
        j = j + 1
    }
    res := 0
    for _, word := range words {
        i, j, g := 0, 0, 0
        for i < len(word) {
            for j+1 < len(word) && word[j+1] == word[j] {
                j++
            }
            if guide[g].ch != word[i] ||
                (guide[g].n == 2 && j-i+1 == 1) ||
                guide[g].n < j-i+1 {
                break
            }
            i, j, g = j+1, j+1, g+1
        }
        if g == len(guide) {
            res++
        }
    }
    return res
}
