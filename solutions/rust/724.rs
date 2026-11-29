// 724. Find Pivot Index
impl Solution {
    pub fn pivot_index(nums: Vec<i32>) -> i32 {
        // 计算整个数组元素之和
        let sm: i64 = nums.iter().map(|&x| x as i64).sum();
        // 当前累积和
        let mut cur: i64 = 0;

        for i in 0..nums.len() {
            // 如果当前累积和等于剩余部分的总和，返回索引 i
            if cur == sm - cur - nums[i] as i64 {
                return i as i32;
            }
            // 更新当前累积和
            cur += nums[i] as i64;
        }
        // 没有找到平衡索引
        -1
    }
}
