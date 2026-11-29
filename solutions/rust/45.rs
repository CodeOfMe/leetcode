// 45. Jump Game II
impl Solution {
    pub fn jump(nums: Vec<i32>) -> i32 {
        // last: 当前这一跳能到达的最远距离; cur: 下一跳能到达的最远; jump: 跳数
        let n = nums.len();
        let (mut last, mut cur, mut jumps, mut i) = (0usize, 0usize, 0i32, 0usize);
        while cur < n.saturating_sub(1) {
            // 遍历当前跳范围内所有点，更新下一跳能到达的最远距离
            while i <= last {
                let reach = i + nums[i] as usize;
                if reach > cur {
                    cur = reach;
                }
                i += 1;
            }
            last = cur;
            jumps += 1;
        }
        jumps
    }
}
