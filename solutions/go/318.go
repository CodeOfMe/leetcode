// 318. Maximum Product of Word Lengths
package sol

import "sort"

// Each word is encoded as a 26-bit mask (bit k set if letter 'a'+k appears).
func maxProduct(words []string) int {
    type word struct{ mask, length int }
    ws := make([]word, 0, len(words))
    // Build the character-set mask and length for each word
    for _, w := range words {
        mask := 0
        for k := 0; k < len(w); k++ {
            mask |= 1 << (w[k] - 'a')
        }
        ws = append(ws, word{mask, len(w)})
    }
    // Sort words by length descending
    sort.Slice(ws, func(i, j int) bool { return ws[i].length > ws[j].length })

    mx := 0
    // Double loop over all possible word pairs
    for i := 0; i < len(ws)-1; i++ {
        for j := i + 1; j < len(ws); j++ {
            prod := ws[i].length * ws[j].length
            // If the current product can't beat the best, break the inner loop
            if prod <= mx {
                break
            } else if ws[i].mask&ws[j].mask == 0 {
                // If the two words share no common character, update the maximum product
                mx = prod
            }
        }
    }
    return mx
}
