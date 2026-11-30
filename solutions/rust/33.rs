// 33. Search in Rotated Sorted Array
impl Solution {
    pub fn search(nums: Vec<i32>, target: i32) -> i32 {
        // 初始化二分查找的左右指针，分别指向首尾元素
        let mut l: i32 = 0;
        let mut r: i32 = nums.len() as i32 - 1;
        while l <= r {
            let mid = (l + r) / 2;
            if nums[mid as usize] == target {
                return mid;
            }
            // 判断目标值与左右边界的关系：三个条件里恰有两个为真时向右收缩，否则向左
            let a = (target < nums[l as usize]) as i32;
            let b = (nums[l as usize] <= nums[mid as usize]) as i32;
            let c = (nums[mid as usize] < target) as i32;
            if a + b + c == 2 {
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        // 未找到目标值返回 -1
        -1
    }
}
