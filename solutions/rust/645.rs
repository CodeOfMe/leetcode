// 645. 错误的集合
impl Solution {
    // 统计次数：出现 2 次的是重复值，1..n 中次数为 0 的是缺失值
    pub fn find_error_nums(nums: Vec<i32>) -> Vec<i32> {
        let mut cnt = vec![0i32; nums.len() + 1];
        for &v in &nums {
            cnt[v as usize] += 1;
        }
        let mut dup = -1;
        let mut miss = -1;
        for i in 1..=nums.len() {
            if cnt[i] == 2 {
                dup = i as i32;
            }
            if cnt[i] == 0 {
                miss = i as i32;
            }
        }
        vec![dup, miss]
    }
}
