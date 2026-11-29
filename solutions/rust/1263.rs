// 1263. Minimum Moves to Move a Box to Their Target Location
use std::collections::{BinaryHeap, HashSet};

// A* 节点：f = moves + 启发式。Rust 的 BinaryHeap 是最大堆，故按 -f 排序
#[derive(PartialEq, Eq)]
struct Node { f: i32, moves: i32, px: i32, py: i32, bx: i32, by: i32 }

impl Ord for Node {
    fn cmp(&self, o: &Self) -> std::cmp::Ordering { self.f.cmp(&o.f).reverse() }
}
impl PartialOrd for Node {
    fn partial_cmp(&self, o: &Self) -> Option<std::cmp::Ordering> { Some(self.cmp(o)) }
}

impl Solution {
    // A* 搜索：状态为 (人物位置, 箱子位置)，启发式为箱子到目标的曼哈顿距离
    pub fn min_push_box(grid: Vec<Vec<char>>) -> i32 {
        let m = grid.len();
        let n = grid[0].len();
        let (mut tx, mut ty, mut bx, mut by, mut px, mut py) = (0, 0, 0, 0, 0, 0);
        for r in 0..m {
            for c in 0..n {
                match grid[r][c] {
                    'T' => { tx = r as i32; ty = c as i32; }
                    'B' => { bx = r as i32; by = c as i32; }
                    'S' => { px = r as i32; py = c as i32; }
                    _ => {}
                }
            }
        }
        let heuristic = |bx: i32, by: i32| -> i32 { (tx - bx).abs() + (ty - by).abs() };

        let mut heap = BinaryHeap::new();
        heap.push(Node { f: heuristic(bx, by), moves: 0, px, py, bx, by });
        let mut visited: HashSet<(i32, i32, i32, i32)> = HashSet::new();
        let dirs = [(0, 1), (1, 0), (-1, 0), (0, -1)];

        while let Some(cur) = heap.pop() {
            if cur.bx == tx && cur.by == ty {
                return cur.moves;
            }
            if !visited.insert((cur.px, cur.py, cur.bx, cur.by)) {
                continue;
            }
            for &(dx, dy) in &dirs {
                let npx = cur.px + dx;
                let npy = cur.py + dy;
                if npx < 0 || npx >= m as i32 || npy < 0 || npy >= n as i32
                    || grid[npx as usize][npy as usize] == '#' {
                    continue;
                }
                let (mut nbx, mut nby) = (cur.bx, cur.by);
                if npx == cur.bx && npy == cur.by {
                    nbx = cur.bx + dx;
                    nby = cur.by + dy;
                    if nbx < 0 || nbx >= m as i32 || nby < 0 || nby >= n as i32
                        || grid[nbx as usize][nby as usize] == '#' {
                        continue;
                    }
                    let nm = cur.moves + 1;
                    heap.push(Node { f: nm + heuristic(nbx, nby), moves: nm, px: npx, py: npy, bx: nbx, by: nby });
                } else {
                    heap.push(Node { f: cur.moves + heuristic(cur.bx, cur.by), moves: cur.moves, px: npx, py: npy, bx: cur.bx, by: cur.by });
                }
            }
        }
        -1
    }
}
