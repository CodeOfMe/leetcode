// 204. Count Primes
impl Solution {
    // 计算小于 n 的质数个数（埃拉托斯特尼筛法）
    pub fn count_primes(n: i32) -> i32 {
        // 如果 n 小于 2，直接返回 0
        if n < 2 {
            return 0;
        }
        let n = n as usize;

        // 初始化布尔数组，标记每个索引是否为质数
        let mut is_prime = vec![true; n];
        is_prime[0] = false;
        is_prime[1] = false; // 0 和 1 不是质数，必须显式排除

        let mut p = 2usize;
        while p * p < n {
            // 如果 is_prime[p] 没有被标记为 false，则 p 是质数
            if is_prime[p] {
                // 标记 p 的倍数为合数
                let mut i = p * p;
                while i < n {
                    is_prime[i] = false;
                    i += p;
                }
            }
            p += 1;
        }

        // 统计数组中 true 的数量，即质数个数
        is_prime.iter().filter(|&&x| x).count() as i32
    }
}
