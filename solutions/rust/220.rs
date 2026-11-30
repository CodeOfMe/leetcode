// 220. Contains Duplicate III
use std::collections::HashMap;

impl Solution {
    // 桶哈希：桶宽为 t+1，检查当前桶与相邻桶内是否存在差值 <= t 的元素
    pub fn contains_nearby_almost_duplicate(nums: Vec<i32>, k: i32, t: i32) -> bool {
        if t < 0 {
            return false;
        }
        let mut d: HashMap<i64, i64> = HashMap::new(); // 桶号 -> 桶内数值
        let w = t as i64 + 1;
        for i in 0..nums.len() {
            let x = nums[i] as i64;
            let m = x.div_euclid(w); // 对齐 Python 的向下取整
            if d.contains_key(&m) {
                return true;
            }
            if let Some(&v) = d.get(&(m - 1)) {
                if x - v <= t as i64 {
                    return true;
                }
            }
            if let Some(&v) = d.get(&(m + 1)) {
                if v - x <= t as i64 {
                    return true;
                }
            }
            d.insert(m, x);
            if i as i32 >= k {
                let old = (nums[i - k as usize] as i64).div_euclid(w);
                d.remove(&old);
            }
        }
        false
    }
}
