// 923. 3Sum With Multiplicity
use std::collections::HashMap;

const MOD_923: i64 = 1_000_000_007;

impl Solution {
    // 统计出现次数，枚举两个值的组合计算满足目标和的三元组数量
    pub fn three_sum_multi(a: Vec<i32>, target: i32) -> i32 {
        // 计数器，keys 保持首次出现顺序（等价 Counter 的 keys）
        let mut c: HashMap<i32, i64> = HashMap::new();
        let mut keys: Vec<i32> = Vec::new();
        for &x in &a {
            if !c.contains_key(&x) {
                keys.push(x);
                c.insert(x, 0);
            }
            *c.get_mut(&x).unwrap() += 1;
        }
        let mut res: i64 = 0;
        // combinations_with_replacement(c, 2)：枚举两个值（可相同）
        for ai in 0..keys.len() {
            for bi in ai..keys.len() {
                let i = keys[ai];
                let j = keys[bi];
                let k = target - i - j;
                if i == j && j == k {
                    let n = c[&i];
                    res += n * (n - 1) * (n - 2) / 6; // C(n,3)
                } else if i == j && j != k {
                    let n = c[&i];
                    res += n * (n - 1) / 2 * *c.get(&k).unwrap_or(&0); // C(n,2)*c[k]
                } else if k > i && k > j {
                    res += c[&i] * c[&j] * *c.get(&k).unwrap_or(&0); // 三个不同
                }
            }
        }
        (res % MOD_923) as i32
    }
}
