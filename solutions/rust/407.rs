// 407. Trapping Rain Water II
use std::cmp::Reverse;
use std::collections::BinaryHeap;

impl Solution {
    // 计算给定高度地图中的雨水量
    pub fn trap_rain_water(height_map: Vec<Vec<i32>>) -> i32 {
        let m = height_map.len();
        let n = if m > 0 { height_map[0].len() } else { 0 };
        if m < 3 || n < 3 {
            return 0;
        }

        // 反向比较的栈类型，构造最小堆；元素 (高度, i, j)
        let mut heap: BinaryHeap<Reverse<(i32, usize, usize)>> = BinaryHeap::new();
        let mut grid = height_map;
        let mut trapped: i64 = 0;

        // 将外圈的格子加入堆中，并标记为已访问（-1）
        for i in 0..m {
            for j in 0..n {
                if i == 0 || i == m - 1 || j == 0 || j == n - 1 {
                    heap.push(Reverse((grid[i][j], i, j)));
                    grid[i][j] = -1;
                }
            }
        }

        let dx = [1i32, -1, 0, 0];
        let dy = [0i32, 0, 1, -1];

        // 处理堆中的每一个格子
        while let Some(Reverse((h, i, j))) = heap.pop() {
            for d in 0..4 {
                let xi = i as i32 + dx[d];
                let yj = j as i32 + dy[d];
                // 检查是否为内部格子且未访问
                if xi > 0 && xi < (m - 1) as i32 && yj > 0 && yj < (n - 1) as i32 {
                    let (x, y) = (xi as usize, yj as usize);
                    if grid[x][y] != -1 {
                        // 计算并累加能存储的水量
                        trapped += (h - grid[x][y]).max(0) as i64;
                        // 将当前格子加入堆中（边界取较大者）
                        heap.push(Reverse((grid[x][y].max(h), x, y)));
                        grid[x][y] = -1; // 标记为已访问
                    }
                }
            }
        }
        trapped as i32
    }
}
