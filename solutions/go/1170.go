// 1170. Compare Strings by Frequency of the Smallest Character
package sol

import "sort"

// f(s) = 最小字符的出现次数
func freq(s string) int {
    minc := s[0]
    for i := 1; i < len(s); i++ {
        if s[i] < minc {
            minc = s[i]
        }
    }
    c := 0
    for i := 0; i < len(s); i++ {
        if s[i] == minc {
            c++
        }
    }
    return c
}

func numSmallerByFrequency(queries []string, words []string) []int {
    f := make([]int, len(words))
    for i, w := range words {
        f[i] = freq(w)
    }
    sort.Ints(f)
    res := make([]int, len(queries))
    for i, q := range queries {
        v := freq(q)
        // 对应 bisect(f, v)（bisect_right）
        res[i] = len(f) - sort.SearchInts(f, v+1)
    }
    return res
}
