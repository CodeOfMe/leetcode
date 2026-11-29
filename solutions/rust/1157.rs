// 1157. Online Majority Element In Subarray
use std::collections::HashMap;

// dp[v] = 元素 v 的出现位置列表（递增）；occur = 按频率降序的 (频率, 值)
pub struct MajorityChecker {
    dp: HashMap<i32, Vec<i32>>,
    occur: Vec<(i32, i32)>, // (频率, 值)
}

impl MajorityChecker {
    fn new(arr: Vec<i32>) -> Self {
        let mut dp: HashMap<i32, Vec<i32>> = HashMap::new();
        for (i, &v) in arr.iter().enumerate() {
            dp.entry(v).or_insert_with(Vec::new).push(i as i32);
        }
        let mut occur: Vec<(i32, i32)> = dp.iter().map(|(k, v)| (v.len() as i32, *k)).collect();
        occur.sort_by(|a, b| b.0.cmp(&a.0));
        MajorityChecker { dp, occur }
    }

    fn query(&mut self, left: i32, right: i32, threshold: i32) -> i32 {
        for &(o, v) in &self.occur {
            if o < threshold {
                break; // 频率不足，后面更小，直接停
            }
            let l = self.dp.get(&v).unwrap();
            // bisect_left / bisect_right 统计 [left,right] 内个数
            let lo = l.partition_point(|&x| x < left);
            let hi = l.partition_point(|&x| x <= right);
            if (hi - lo) as i32 >= threshold {
                return v;
            }
        }
        -1
    }
}
