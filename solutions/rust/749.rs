// 749. Contain Virus
use std::collections::HashSet;

impl Solution {
    // 忠实还原 Python：反复隔离边界最大的感染区，然后让其余感染区扩散，直到无新感染。
    // grid 值：1=活跃感染，0=未感染，2=已隔离。
    fn inb(n: usize, m: usize, r: i32, c: i32) -> bool {
        r >= 0 && r < n as i32 && c >= 0 && c < m as i32
    }

    pub fn contain_virus(mut grid: Vec<Vec<i32>>) -> i32 {
        if grid.is_empty() {
            return 0;
        }
        let n = grid.len();
        let m = grid[0].len();
        let dr = [-1i32, 1, 0, 0];
        let dc = [0i32, 0, -1, 1];
        let mut gwalls = 0i32;
        loop {
            // 找出所有由 1 构成的连通区域
            let mut seen = vec![vec![false; m]; n];
            let mut regs: Vec<Vec<(i32, i32)>> = Vec::new();
            for r in 0..n {
                for c in 0..m {
                    if grid[r][c] == 1 && !seen[r][c] {
                        let mut reg: Vec<(i32, i32)> = Vec::new();
                        let mut front: Vec<(i32, i32)> = vec![(r as i32, c as i32)];
                        seen[r][c] = true;
                        while let Some((cr, cc)) = front.pop() {
                            reg.push((cr, cc));
                            for d in 0..4 {
                                let (rr, cc2) = (cr + dr[d], cc + dc[d]);
                                if Self::inb(n, m, rr, cc2) && grid[rr as usize][cc2 as usize] == 1
                                    && !seen[rr as usize][cc2 as usize] {
                                    seen[rr as usize][cc2 as usize] = true;
                                    front.push((rr, cc2));
                                }
                            }
                        }
                        regs.push(reg);
                    }
                }
            }
            if regs.is_empty() {
                break;
            }
            // 区域边界（值为 0 的相邻格）
            let bounds: Vec<HashSet<(i32, i32)>> = regs.iter().map(|reg| {
                let mut bound = HashSet::new();
                for &(r, c) in reg {
                    for d in 0..4 {
                        let (rr, cc) = (r + dr[d], c + dc[d]);
                        if Self::inb(n, m, rr, cc) && grid[rr as usize][cc as usize] == 0 {
                            bound.insert((rr, cc));
                        }
                    }
                }
                bound
            }).collect();
            // 找出边界最大的区域（并列取先出现者，与 Python max 一致）
            let mut best = 0usize;
            let mut bestb = -1i32;
            for i in 0..regs.len() {
                if (bounds[i].len() as i32) > bestb {
                    bestb = bounds[i].len() as i32;
                    best = i;
                }
            }
            // 隔离区域所需墙数
            let rs: HashSet<(i32, i32)> = regs[best].iter().copied().collect();
            for &(r, c) in &bounds[best] {
                for d in 0..4 {
                    let (rr, cc) = (r + dr[d], c + dc[d]);
                    if Self::inb(n, m, rr, cc) && grid[rr as usize][cc as usize] == 1
                        && rs.contains(&(rr, cc)) {
                        gwalls += 1;
                    }
                }
            }
            // 将选定区域标记为已隔离（2）
            for &(r, c) in &regs[best] {
                grid[r as usize][c as usize] = 2;
            }
            // 新的感染扩散
            let mut infected: HashSet<(i32, i32)> = HashSet::new();
            for r in 0..n {
                for c in 0..m {
                    if grid[r][c] == 1 {
                        for d in 0..4 {
                            let (rr, cc) = (r as i32 + dr[d], c as i32 + dc[d]);
                            if Self::inb(n, m, rr, cc) && grid[rr as usize][cc as usize] == 0 {
                                infected.insert((rr, cc));
                            }
                        }
                    }
                }
            }
            for &(r, c) in &infected {
                grid[r as usize][c as usize] = 1;
            }
            if infected.is_empty() {
                break;
            }
        }
        gwalls
    }
}
