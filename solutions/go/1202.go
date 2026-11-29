// 1202. Smallest String With Swaps
package sol

import "sort"

type uf struct{ p []int }

func (u *uf) find(x int) int {
    if x != u.p[x] {
        u.p[x] = u.find(u.p[x]) // 路径压缩
    }
    return u.p[x]
}
func (u *uf) union(x, y int) { u.p[u.find(x)] = u.find(y) }

// 并查集按连通分量收集字符，排序后按位置取最小字符
func smallestStringWithSwaps(s string, pairs [][]int) string {
    n := len(s)
    u := &uf{p: make([]int, n)}
    for i := range u.p {
        u.p[i] = i
    }
    for _, pr := range pairs {
        u.union(pr[0], pr[1])
    }

    m := map[int][]rune{} // 连通分量 -> 字符
    for i := 0; i < n; i++ {
        r := u.find(i)
        m[r] = append(m[r], rune(s[i]))
    }
    for _, v := range m {
        sort.Slice(v, func(i, j int) bool { return v[i] < v[j] }) // 升序
    }

    idx := map[int]int{}
    res := make([]rune, n)
    for i := 0; i < n; i++ {
        r := u.find(i)
        res[i] = m[r][idx[r]]
        idx[r]++
    }
    return string(res)
}
