// 952. Largest Component Size by Common Factor
package sol

func largestComponentSize(A []int) int {
    n := len(A)
    parent := make([]int, n)
    for i := range parent {
        parent[i] = i
    }
    var find func(int) int
    find = func(i int) int {
        if parent[i] != i {
            parent[i] = find(parent[i])
        }
        return parent[i]
    }
    primeFactors := func(x int) []int {
        res := []int{}
        if x%2 == 0 {
            res = append(res, 2)
            for x%2 == 0 {
                x /= 2
            }
        }
        for i := 3; i*i <= x; i += 2 {
            if x%i == 0 {
                res = append(res, i)
                for x%i == 0 {
                    x /= i
                }
            }
        }
        if x > 2 {
            res = append(res, x)
        }
        return res
    }
    dic := map[int]int{} // 质因数 -> 最近出现的索引
    for i, x := range A {
        for _, p := range primeFactors(x) {
            if j, ok := dic[p]; ok {
                parent[find(i)] = find(j)
            }
            dic[p] = i
        }
    }
    cnt := map[int]int{}
    best := 0
    for i := 0; i < n; i++ {
        cnt[find(i)]++
        if cnt[find(i)] > best {
            best = cnt[find(i)]
        }
    }
    return best
}
