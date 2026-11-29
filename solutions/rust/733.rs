// 733. Flood Fill
use std::collections::VecDeque;

impl Solution {
    pub fn flood_fill(
        mut image: Vec<Vec<i32>>,
        sr: i32,
        sc: i32,
        new_color: i32,
    ) -> Vec<Vec<i32>> {
        // 获取初始颜色和图片尺寸
        let old = image[sr as usize][sc as usize];
        let m = image.len() as i32;
        let n = image[0].len() as i32;

        // 初始颜色等于新颜色则无需操作
        if old != new_color {
            // 初始化队列
            let mut q: VecDeque<(i32, i32)> = VecDeque::new();
            q.push_back((sr, sc));
            while let Some((i, j)) = q.pop_front() {
                // 更新当前位置颜色
                image[i as usize][j as usize] = new_color;
                // 遍历四个方向
                for (x, y) in [(i - 1, j), (i + 1, j), (i, j - 1), (i, j + 1)] {
                    if x >= 0 && x < m && y >= 0 && y < n && image[x as usize][y as usize] == old {
                        q.push_back((x, y));
                    }
                }
            }
        }
        image
    }
}
