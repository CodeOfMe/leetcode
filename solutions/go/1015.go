// 1015. Smallest Integer Divisible by K
package sol

// smallestRepunitDivByK 找最短全 1 序列使其能被 K 整除。
// Python 用 used 集合检测环；这里用鸽笼原理等价改写：
// 余数在 [0,K) 内，若中途重复则永不归零，跑满 K 步未归零即返回 -1。
func smallestRepunitDivByK(K int) int {
    mod, cnt := 1%K, 1
    for mod != 0 && cnt <= K {
        mod = (mod*10 + 1) % K
        cnt++
    }
    if mod == 0 {
        return cnt
    }
    return -1
}
