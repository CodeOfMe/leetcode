// 997. Find the Town Judge
impl Solution {
    pub fn find_judge(n: i32, trust: Vec<Vec<i32>>) -> i32 {
        // 法官：出度 0 且入度 N-1。用度统计等价 Python Counter(most_common)。
        let n = n as usize;
        let mut indeg = vec![0i32; n + 1];
        let mut outdeg = vec![0i32; n + 1];
        for t in &trust {
            outdeg[t[0] as usize] += 1;
            indeg[t[1] as usize] += 1;
        }
        for j in 1..=n {
            if outdeg[j] == 0 && indeg[j] == (n as i32) - 1 {
                return j as i32;
            }
        }
        -1
    }
}
