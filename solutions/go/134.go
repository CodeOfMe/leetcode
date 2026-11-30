// 134. Gas Station
package sol

// 贪心：累计油量 cur，一旦为负则从下一站重新开始；最后用总油量判断能否成环
func canCompleteCircuit(gas []int, cost []int) int {
    var cur, index int
    var sumGas, sumCost int
    n := len(gas)

    // 遍历每个站，累计净油量
    for i := 0; i < n; i++ {
        cur += gas[i] - cost[i]
        sumGas += gas[i]
        sumCost += cost[i]
        // 一旦当前余额为负，重置并从下一站出发
        if cur < 0 {
            cur = 0
            index = i + 1
        }
    }

    // 起点合法且总油量不小于总成本，则返回起点，否则 -1
    if index < n && sumGas >= sumCost {
        return index
    }
    return -1
}
