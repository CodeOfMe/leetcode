// 134. Gas Station
impl Solution {
    // 贪心：累计油量 cur，一旦为负则从下一站重新开始；最后用总油量判断能否成环
    pub fn can_complete_circuit(gas: Vec<i32>, cost: Vec<i32>) -> i32 {
        let mut cur: i64 = 0;
        let mut index: i64 = 0;
        let mut sum_gas: i64 = 0;
        let mut sum_cost: i64 = 0;
        let n = gas.len();

        // 遍历每个站，累计净油量
        for i in 0..n {
            cur += gas[i] as i64 - cost[i] as i64;
            sum_gas += gas[i] as i64;
            sum_cost += cost[i] as i64;
            // 一旦当前余额为负，重置并从下一站出发
            if cur < 0 {
                cur = 0;
                index = i as i64 + 1;
            }
        }

        // 起点合法且总油量不小于总成本，则返回起点，否则 -1
        if index < n as i64 && sum_gas >= sum_cost {
            index as i32
        } else {
            -1
        }
    }
}
