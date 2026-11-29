// 992. Subarrays with K Different Integers
use std::collections::HashMap;

impl Solution {
    // 统计最多 K 种不同整数的子数组数
    fn at_most_k(a: &[i32], mut k: i32) -> i32 {
        let mut count: HashMap<i32, i32> = HashMap::new();
        let mut res: i32 = 0;
        let mut i = 0usize;
        for j in 0..a.len() {
            if *count.entry(a[j]).or_insert(0) == 0 {
                k -= 1;
            }
            *count.entry(a[j]).or_insert(0) += 1;
            while k < 0 {
                let v = count.get_mut(&a[i]).unwrap();
                *v -= 1;
                if *v == 0 {
                    k += 1;
                }
                i += 1;
            }
            res += (j - i + 1) as i32;
        }
        res
    }

    pub fn subarrays_with_k_distinct(a: Vec<i32>, k: i32) -> i32 {
        // 恰好 K 种 = 最多 K 种 - 最多 K-1 种
        Self::at_most_k(&a, k) - Self::at_most_k(&a, k - 1)
    }
}
