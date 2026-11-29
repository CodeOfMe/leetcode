// 88. Merge Sorted Array
// 把 nums2 合并进 nums1，nums1 前 m 个元素有效、nums2 前 n 个有效，结果写回 nums1
impl Solution {
    pub fn merge(nums1: &mut Vec<i32>, m: i32, nums2: Vec<i32>, n: i32) {
        let mut m = m as usize;
        let mut n = n as usize;

        // 双指针从后向前比较和填充元素
        while m > 0 && n > 0 {
            if nums1[m - 1] >= nums2[n - 1] {
                nums1[m + n - 1] = nums1[m - 1];
                m -= 1;
            } else {
                nums1[m + n - 1] = nums2[n - 1];
                n -= 1;
            }
        }
        // 把剩余的 nums2 元素填充到 nums1 中
        if n > 0 {
            nums1[..n].copy_from_slice(&nums2[..n]);
        }
    }
}
