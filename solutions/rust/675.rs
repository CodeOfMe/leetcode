// 675. Cut Off Trees for Golf Event
use std::collections::{HashSet, VecDeque};

impl Solution {
    // 0-1 BFS：向目标方向的边权 0（压入队首），远离目标的边权 1（压入队尾）。
    fn hadlocks(forest: &Vec<Vec<i32>>, sr: usize, sc: usize, tr: usize, tc: usize) -> i32 {
        let r_rows = forest.len() as i32;
        let c_cols = forest[0].len() as i32;
        let mut processed: HashSet<(i32, i32)> = HashSet::new();
        let mut dq: VecDeque<(i32, i32, i32)> = VecDeque::new();
        dq.push_back((0, sr as i32, sc as i32));
        while let Some((detours, r, c)) = dq.pop_front() {
            if !processed.contains(&(r, c)) {
                processed.insert((r, c));
                if r == tr as i32 && c == tc as i32 {
                    return ((sr as i32 - tr as i32).abs())
                        + ((sc as i32 - tc as i32).abs())
                        + 2 * detours;
                }
                // 四个方向，closer 表示该步是否更接近目标
                let dirs: [(i32, i32, bool); 4] = [
                    (r - 1, c, r > tr as i32),
                    (r + 1, c, r < tr as i32),
                    (r, c - 1, c > tc as i32),
                    (r, c + 1, c < tc as i32),
                ];
                for (nr, nc, closer) in dirs {
                    if nr >= 0 && nr < r_rows && nc >= 0 && nc < c_cols
                        && forest[nr as usize][nc as usize] != 0 {
                        if closer {
                            dq.push_front((detours, nr, nc));
                        } else {
                            dq.push_back((detours + 1, nr, nc));
                        }
                    }
                }
            }
        }
        -1
    }

    // 把所有树按高度排序，依次累加相邻两点间最短距离。
    pub fn cut_off_tree(forest: Vec<Vec<i32>>) -> i32 {
        let mut trees: Vec<(i32, i32, i32)> = Vec::new();
        for r in 0..forest.len() {
            for c in 0..forest[0].len() {
                if forest[r][c] > 1 {
                    trees.push((forest[r][c], r as i32, c as i32));
                }
            }
        }
        trees.sort();
        let (mut sr, mut sc, mut ans) = (0usize, 0usize, 0i32);
        for &(_, tr, tc) in &trees {
            let d = Self::hadlocks(&forest, sr, sc, tr as usize, tc as usize);
            if d < 0 {
                return -1;
            }
            ans += d;
            sr = tr as usize;
            sc = tc as usize;
        }
        ans
    }
}
