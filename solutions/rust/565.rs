// 565. Array Nesting
impl Solution {
    // 沿 nums[i] 跳转构成若干环，返回最长环的长度
    pub fn array_nesting(nums: Vec<i32>) -> i32 {
        let n = nums.len();
        let mut visited = vec![false; n];
        let mut best = 0;
        for i0 in 0..n {
            if visited[i0] {
                continue; // 该下标已属于某个处理过的环
            }
            let start = i0;
            let mut i = i0;
            let mut len = 1; // 环的第一个节点计数为 1
            visited[i] = true;
            while nums[i] as usize != start {
                // 未回到起点就继续
                len += 1; // 增加当前环长度
                i = nums[i] as usize; // 跳到下一个位置
                visited[i] = true; // 标记新节点已访问
            }
            best = std::cmp::max(best, len);
        }
        best as i32 // 所有环的最大长度
    }
}
