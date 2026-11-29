// 77. Combinations
impl Solution {
    // 忠实还原 Python 的 BFS 式逐数字扩展：维护当前组合集合，
    // 每加入一个数字 num，就把 num 追加到所有长度 < k 的已有组合后面。
    pub fn combine(n: i32, k: i32) -> Vec<Vec<i32>> {
        let mut bfs: Vec<Vec<i32>> = vec![vec![]];   // 初始一个空组合
        for num in 1..=n {
            let base = bfs.len();
            for i in 0..base {
                if (bfs[i].len() as i32) < k {
                    let mut arr = bfs[i].clone();
                    arr.push(num);
                    bfs.push(arr);
                }
            }
        }
        bfs.into_iter().filter(|arr| arr.len() as i32 == k).collect()
    }
}
