// 440. Kth Smallest in Lexicographical Order
// 字典序第 k 小：cur 从 1 开始，统计 [cur, cur+1) 字典序前缀下的节点数 steps，
// 若 steps <= k 则跳过整个前缀 (cur+=1)，否则进入下一层 (cur*=10)。
impl Solution {
    pub fn find_kth_number(n: i32, k: i32) -> i32 {
        let n = n as i64;
        let cal_steps = |n1: i64, n2: i64| -> i64 {
            let mut steps = 0i64;
            let mut n1 = n1;
            let mut n2 = n2;
            while n1 <= n {
                steps += (n + 1).min(n2) - n1;
                n1 *= 10;
                n2 *= 10;
            }
            steps
        };
        let mut cur = 1i64;
        let mut kk = k as i64 - 1;
        while kk != 0 {
            let steps = cal_steps(cur, cur + 1);
            if steps <= kk {
                cur += 1;
                kk -= steps;
            } else {
                cur *= 10;
                kk -= 1;
            }
        }
        cur as i32
    }
}
