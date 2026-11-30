// 447. Number of Boomerangs
package sol

// 对每个点统计到其它点的距离频次，相同距离 c 个贡献 c*(c-1)
func numberOfBoomerangs(points [][]int) int {
    res := 0
    for _, p := range points {
        dic := map[int]int{}
        for _, q := range points {
            dx := p[0] - q[0]
            dy := p[1] - q[1]
            dic[dx*dx+dy*dy]++
        }
        for _, c := range dic {
            res += c * (c - 1)
        }
    }
    return res
}
