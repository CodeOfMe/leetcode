// 41. First Missing Positive
impl Solution {
    pub fn first_missing_positive(nums: Vec<i32>) -> i32 {
        // 排序后从小到大扫描，res 记录当前缺失的最小正整数
        let mut s = nums;
        s.sort();
        let mut res: i32 = 1;
        for num in s {
            if num == res {
                res += 1;
            }
        }
        res
    }
}
