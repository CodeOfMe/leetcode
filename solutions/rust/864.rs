// 864. Shortest Path to Get All Keys
use std::cmp::Reverse;
use std::collections::BinaryHeap;
use std::collections::HashSet;

impl Solution {
    // 状态压缩 BFS（小顶堆按步数），找收集所有钥匙的最短路径，不可达返回 -1
    pub fn shortest_path_all_keys(grid: Vec<String>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let mut fin = 0;
        let (mut si, mut sj) = (0, 0);
        let g: Vec<Vec<u8>> = grid.iter().map(|s| s.as_bytes().to_vec()).collect();
        for i in 0..m {
            for j in 0..n {
                let ch = g[i][j];
                if ch >= b'a' && ch <= b'f' {
                    fin |= 1 << (ch - b'a');
                } else if ch == b'@' {
                    si = i;
                    sj = j;
                }
            }
        }
        // 元素 (moves, x, y, state)，Reverse 构成小顶堆
        let mut heap: BinaryHeap<Reverse<(i32, usize, usize, i32)>> = BinaryHeap::new();
        let mut memo: HashSet<(i32, usize, usize)> = HashSet::new();
        heap.push(Reverse((0, si, sj, 0)));
        let dx = [1isize, -1, 0, 0];
        let dy = [0isize, 0, 1, -1];

        while let Some(&Reverse((moves, i, j, state))) = heap.peek() {
            heap.pop();
            if state == fin {
                return moves;
            }
            for d in 0..4 {
                let xi = i as isize + dx[d];
                let yi = j as isize + dy[d];
                if xi < 0 || xi >= m as isize || yi < 0 || yi >= n as isize {
                    continue;
                }
                let (x, y) = (xi as usize, yi as usize);
                let ch = g[x][y];
                if ch == b'#' {
                    continue;
                }
                // 遇到锁门但没拿到对应钥匙则跳过
                if ch >= b'A' && ch <= b'F' && state & (1 << (ch - b'A')) == 0 {
                    continue;
                }
                let mut new_state = state;
                if ch >= b'a' && ch <= b'f' {
                    new_state |= 1 << (ch - b'a');
                }
                if memo.insert((new_state, x, y)) {
                    heap.push(Reverse((moves + 1, x, y, new_state)));
                }
            }
        }
        -1
    }
}
