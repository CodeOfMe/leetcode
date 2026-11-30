// 347. Top K Frequent Elements
use std::collections::HashMap;

impl Solution {
    // 忠实还原 Python 里 Counter(nums).most_common(k)：统计频率后按频率降序取前 k 个。
    pub fn top_k_frequent(nums: Vec<i32>, k: i32) -> Vec<i32> {
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for &x in &nums {
            *cnt.entry(x).or_insert(0) += 1;
        }
        let mut v: Vec<(i32, i32)> = cnt.into_iter().collect();
        // 按频率降序排序
        v.sort_by(|a, b| b.1.cmp(&a.1));
        v.into_iter().take(k as usize).map(|(key, _)| key).collect()
    }
}
