// 611. Triangle Number
impl Solution {
    pub fn triangle_number(mut nums: Vec<i32>) -> i32 {
        let n = nums.len();
        nums.sort_unstable();   // 对输入数组进行排序，便于后续操作

        let mut res = 0i32;
        // 从右向左遍历，减少不必要的计算
        for i in (2..n).rev() {
            let mut j = i - 1;   // 定义双指针 j 和 k
            let mut k = 0usize;
            while k < j {         // 当 j > k 时继续循环
                if nums[j] + nums[k] > nums[i] {   // 判断是否能构成三角形
                    res += (j - k) as i32;   // 满足条件则计算个数并累加
                    j -= 1;                   // 更新指针位置
                } else {
                    k += 1;                   // 移动左指针，寻找可能的组合
                }
            }
        }
        res
    }
}
