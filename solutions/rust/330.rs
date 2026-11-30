// 330. Patching Array
impl Solution {
    // 贪心：miss 表示当前无法覆盖的最小值，能覆盖 [1, miss)
    pub fn min_patches(nums: Vec<i32>, n: i32) -> i32 {
        let mut miss: i64 = 1; // 当前缺失的目标值
        let mut added = 0i32;
        let mut i = 0usize;
        // 当缺失值小于等于目标值时，继续循环
        while miss <= n as i64 {
            if i < nums.len() && (nums[i] as i64) <= miss {
                // 当前数字可以覆盖到 miss，扩展覆盖范围并前进索引
                miss += nums[i] as i64;
                i += 1;
            } else {
                // 否则添加补丁 miss，覆盖范围翻倍
                miss *= 2;
                added += 1;
            }
        }
        added
    }
}
