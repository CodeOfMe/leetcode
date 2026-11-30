// 462. Minimum Moves to Equal Array Elements II
impl Solution {
    // 排序后取中位数 m = nums[(n-1)/2]，答案是所有元素到中位数的距离之和
    pub fn min_moves2(mut nums: Vec<i32>) -> i32 {
        nums.sort_unstable();
        let m = nums[(nums.len() - 1) / 2] as i64;
        let res: i64 = nums.iter().map(|&num| (num as i64 - m).abs()).sum();
        res as i32
    }
}
