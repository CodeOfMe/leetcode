// 773. Sliding Puzzle
use std::collections::HashSet;

impl Solution {
    pub fn sliding_puzzle(board: Vec<Vec<i32>>) -> i32 {
        // BFS 逐层扩展，棋盘展平成字符串，到达 "123450" 返回层数
        let moves: Vec<Vec<usize>> =
            vec![vec![1, 3], vec![0, 2, 4], vec![1, 5], vec![0, 4], vec![1, 3, 5], vec![2, 4]];
        let mut s: Vec<u8> = Vec::new();
        for row in &board {
            for &c in row {
                s.push(b'0' + c as u8);
            }
        }
        let mut used: HashSet<Vec<u8>> = HashSet::new();
        let zero = s.iter().position(|&c| c == b'0').unwrap();
        let mut q: Vec<(Vec<u8>, usize)> = vec![(s, zero)];
        let mut cnt = 0;
        while !q.is_empty() {
            let mut nw: Vec<(Vec<u8>, usize)> = Vec::new();
            for (cur, i) in q {
                used.insert(cur.clone());
                if cur == b"123450".to_vec() {
                    return cnt;
                }
                for &mv in &moves[i] {
                    let mut ns = cur.clone();
                    ns.swap(i, mv);
                    if !used.contains(&ns) {
                        nw.push((ns, mv));
                    }
                }
            }
            cnt += 1;
            q = nw;
        }
        -1
    }
}
