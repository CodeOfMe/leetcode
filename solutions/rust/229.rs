// 229. Majority Element II
impl Solution {
    // 摩尔投票法找出现次数超过 n/3 的元素（最多两个候选），再用 count 验证
    pub fn majority_element(nums: Vec<i32>) -> Vec<i32> {
        let (mut c1, mut c2) = (0, 1);
        let (mut cnt1, mut cnt2) = (0, 0);
        for &num in &nums {
            if num == c1 {
                cnt1 += 1;
            } else if num == c2 {
                cnt2 += 1;
            } else if cnt1 == 0 {
                c1 = num;
                cnt1 = 1;
            } else if cnt2 == 0 {
                c2 = num;
                cnt2 = 1;
            } else {
                cnt1 -= 1;
                cnt2 -= 1;
            }
        }
        let n = nums.len() / 3;
        let count = |x: i32| nums.iter().filter(|&&v| v == x).count();
        let mut res = Vec::new();
        if count(c1) > n {
            res.push(c1);
        }
        if count(c2) > n {
            res.push(c2);
        }
        res
    }
}
