// 442. Find All Duplicates in an Array
// 寻找数组中重复的元素：利用原地取反标记。
// 对每个 nums[i]，看 abs(nums[i])-1 位置：若该位置数值 < 0 表示之前已访问过，加入结果；
// 否则把该位置取反，标记为已访问。
impl Solution {
    pub fn find_duplicates(mut nums: Vec<i32>) -> Vec<i32> {
        let mut out: Vec<i32> = Vec::new();
        for i in 0..nums.len() {
            let v = nums[i].abs();
            if nums[(v - 1) as usize] < 0 {
                out.push(v); // 之前已访问过，加入结果
            } else {
                nums[(v - 1) as usize] *= -1; // 取反标记为已访问
            }
        }
        out
    }
}
