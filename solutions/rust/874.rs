// 874. Walking Robot Simulation
use std::collections::HashSet;

impl Solution {
    // 方向 下/左/上/右，d 为当前方向索引；障碍物用 HashSet 查找
    pub fn robot_sim(commands: Vec<i32>, obstacles: Vec<Vec<i32>>) -> i32 {
        let dirs = [(-1, 0), (0, -1), (1, 0), (0, 1)];
        let mut obs: HashSet<(i32, i32)> = HashSet::new();
        for o in &obstacles {
            obs.insert((o[0], o[1]));
        }

        let (mut i, mut j, mut d, mut mx) = (0, 0, 3usize, 0);
        for mut command in commands {
            if command == -2 {
                d = (d + 1) % 4; // 右转
            } else if command == -1 {
                d = (d + 3) % 4; // 左转
            } else {
                let (x, y) = dirs[d];
                while command > 0 && !obs.contains(&(i + x, j + y)) {
                    i += x;
                    j += y;
                    command -= 1;
                }
            }
            mx = mx.max(i * i + j * j);
        }
        mx
    }
}
