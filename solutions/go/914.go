// 914. X of a Kind in a Deck of Cards
package sol

func gcd914(a, b int) int {
    for b != 0 {
        a, b = b, a%b
    }
    return a
}

func hasGroupsSizeX(deck []int) bool {
    // 统计每张牌的数量，再对所有数量求最大公约数，只要 GCD >= 2 就能分组
    cnt := map[int]int{}
    for _, v := range deck {
        cnt[v]++
    }
    g := 0
    for _, c := range cnt {
        g = gcd914(g, c)
    }
    return g != 1
}
