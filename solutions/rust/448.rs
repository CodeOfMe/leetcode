// 448. Find All Numbers Disappeared in an Array
impl Solution {
    // 标记出现过的数，收集 1..n 中缺失的（与 Python 集合差等价）
    pub fn find_disappeared_numbers(nums: Vec<i32>) -> Vec<i32> {
        let n = nums.len();
        let mut seen = vec![false; n + 1];
        for &x in &nums {
            seen[x as usize] = true;
        }
        (1..=n).filter(|x| !seen[*x]).map(|x| x as i32).collect()
    }
}
