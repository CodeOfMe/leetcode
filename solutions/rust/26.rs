// 26. Remove Duplicates from Sorted Array
impl Solution {
    pub fn remove_duplicates(mut nums: Vec<i32>) -> i32 {
        // 逆向遍历，删除相邻相等的元素，返回删除的元素个数（与原 Python 语义一致）
        let n = nums.len();
        // 从倒数第二个元素开始向前检查相邻两个元素是否相等，相等则删除该元素
        let mut i = n as i64 - 1;
        while i >= 1 {
            let idx = i as usize;
            if idx < nums.len() && nums[idx] == nums[idx - 1] {
                nums.remove(idx); // 删除索引 i 处的元素
            }
            i -= 1;
        }
        (n - nums.len()) as i32 // 返回删除的元素个数
    }
}
