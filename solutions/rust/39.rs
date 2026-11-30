// 39. Combination Sum
impl Solution {
    pub fn combination_sum(candidates: Vec<i32>, target: i32) -> Vec<Vec<i32>> {
        // 迭代栈：每个状态记录 (当前和, 当前组合, 起始下标)，忠实还原 Python 的栈解法
        let mut result: Vec<Vec<i32>> = Vec::new();
        let n = candidates.len();
        let mut stack: Vec<(i32, Vec<i32>, usize)> = vec![(0, Vec::new(), 0)];

        while let Some((sum, path, right)) = stack.pop() {
            for i in right..n {
                let ns = sum + candidates[i];
                if ns < target {
                    let mut np = path.clone();
                    np.push(candidates[i]);
                    stack.push((ns, np, i));
                } else if ns == target {
                    let mut sol = path.clone();
                    sol.push(candidates[i]);
                    result.push(sol);
                }
            }
        }
        result
    }
}
