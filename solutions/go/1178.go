// 1178. Number of Valid Words for Each Puzzle
package sol

// 单词字母集合压成 bitmask 去重计数；每个谜题固定首字母 must，
// 枚举剩余字母的所有子集 sub，累加 cnt[sub|must]，与 Python 枚举 combinations 等价。
func getmask(w string) int {
    m := 0
    for i := 0; i < len(w); i++ {
        m |= 1 << (w[i] - 'a')
    }
    return m
}

func findNumOfValidWords(words []string, puzzles []string) []int {
    cnt := map[int]int{}
    for _, w := range words {
        cnt[getmask(w)]++
    }
    res := make([]int, len(puzzles))
    for i, p := range puzzles {
        must := 1 << (p[0] - 'a')
        mask := getmask(p) ^ must // rest
        total := 0
        sub := mask
        for {
            total += cnt[sub|must]
            if sub == 0 {
                break
            }
            sub = (sub - 1) & mask
        }
        res[i] = total
    }
    return res
}
