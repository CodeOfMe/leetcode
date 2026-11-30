// 34. Find First and Last Position of Element in Sorted Array
impl Solution {
    // 搜索目标值 target 在有序数组 nums 中的起始和结束位置
    pub fn search_range(nums: Vec<i32>, target: i32) -> Vec<i32> {
        // 使用二分查找确定左边界（bisect_left）
        let mut lo: usize = 0;
        let mut hi: usize = nums.len();
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if nums[mid] < target {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        let l = lo;

        // 使用二分查找确定右边界（bisect_right），再减 1 得到正确索引
        let mut lo2: usize = 0;
        let mut hi2: usize = nums.len();
        while lo2 < hi2 {
            let mid = lo2 + (hi2 - lo2) / 2;
            if nums[mid] <= target {
                lo2 = mid + 1;
            } else {
                hi2 = mid;
            }
        }
        let r = lo2 as i64 - 1;

        // 检查左右边界是否有效
        if (l as i64) <= r {
            vec![l as i32, r as i32]
        } else {
            vec![-1, -1]
        }
    }
}
