// 1175. Prime Arrangements
package sol

func fact(x int) int64 {
    var r int64 = 1
    const MOD int64 = 1000000007
    for i := 2; i <= x; i++ {
        r = r * int64(i) % MOD
    }
    return r
}

func numPrimeArrangements(n int) int {
    primes := []int{2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97}
    // 对应 Python 的 bisect(primes, n)：第一个 > n 的位置即 <= n 的个数
    lo, hi := 0, len(primes)
    for lo < hi {
        m := (lo + hi) / 2
        if primes[m] <= n {
            lo = m + 1
        } else {
            hi = m
        }
    }
    cnt := lo
    const MOD int64 = 1000000007
    return int(fact(cnt) * fact(n-cnt) % MOD)
}
