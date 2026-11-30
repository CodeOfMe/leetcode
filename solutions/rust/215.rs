// 215. Kth Largest Element in an Array
impl Solution {
    // Python 用 heapq.nlargest(k, nums)[-1]，即第 k 大；排序后取 nums[n-k] 等价
    pub fn find_kth_largest(mut nums: Vec<i32>, k: i32) -> i32 {
        nums.sort_unstable();
        nums[nums.len() - k as usize]
    }
}
