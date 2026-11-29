// 778. Swim in Rising Water
use std::collections::{BinaryHeap, HashSet};
use std::cmp::Reverse;

impl Solution {
    pub fn swim_in_water(grid: Vec<Vec<i32>>) -> i32 {
        // 用最小堆解决游泳问题：从起点开始，每次选取高度最小且未访问过的格子。
        let n = grid.len();
        let mut heap: BinaryHeap<Reverse<(i32, usize, usize)>> = BinaryHeap::new();
        let mut visited: HashSet<(usize, usize)> = HashSet::new();
        let mut res = 0;

        heap.push(Reverse((grid[0][0], 0, 0)));

        loop {
            let Reverse((d, i, j)) = heap.pop().unwrap();
            // 更新最大高度
            if d > res {
                res = d;
            }
            // 判断是否到达终点
            if i == n - 1 && j == n - 1 {
                return res;
            }
            // 遍历相邻格子，未访问且在范围内则入堆
            let dirs: [(i64, i64); 4] = [(-1, 0), (1, 0), (0, -1), (0, 1)];
            for (dx, dy) in dirs.iter() {
                let x = i as i64 + dx;
                let y = j as i64 + dy;
                if x >= 0 && x < n as i64 && y >= 0 && y < n as i64 {
                    let (x, y) = (x as usize, y as usize);
                    if !visited.contains(&(x, y)) {
                        visited.insert((x, y));
                        heap.push(Reverse((grid[x][y], x, y)));
                    }
                }
            }
        }
    }
}
