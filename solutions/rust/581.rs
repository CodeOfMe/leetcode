// 581. Shortest Unsorted Continuous Subarray
impl Solution {
    // 寻找数组中未排序的子数组长度：排序后比较首尾不匹配位置
    pub fn find_unsorted_subarray(nums: Vec<i32>) -> i32 {
        let mut arr = nums.clone();
        arr.sort_unstable();
        let n = arr.len();

        let mut i = n;
        if n > 0 {
            i = 0;
            while i < n && arr[i] == nums[i] {
                i += 1;
            }
        }
        let mut j = if n > 0 { n - 1 } else { 0 };
        while j > 0 && arr[j] == nums[j] {
            j -= 1;
        }

        if i < j {
            (j - i + 1) as i32
        } else {
            0
        }
    }
}
