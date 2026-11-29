// 4. Median of Two Sorted Arrays
impl Solution {
    pub fn find_median_sorted_arrays(nums1: Vec<i32>, nums2: Vec<i32>) -> f64 {
        // 合并两个有序数组，并排序
        let mut arr: Vec<i32> = nums1.into_iter().chain(nums2).collect();
        arr.sort();

        let n = arr.len();
        if n % 2 == 0 {
            // 长度为偶数，中位数是中间两个数的平均值
            (arr[n / 2] + arr[n / 2 - 1]) as f64 / 2.0
        } else {
            // 长度为奇数，中位数是中间的那个数
            arr[n / 2] as f64
        }
    }
}
