// 943. Find the Shortest Superstring
struct Helper {
    u: Vec<String>,
    ov: Vec<Vec<usize>>,
    succ_mask: Vec<u32>,
    res: String,
}

// 最大前缀重叠：b 的前缀落在 a 的后缀上
fn overlap(a: &str, b: &str) -> usize {
    let (la, lb) = (a.len(), b.len());
    for i in (1..=lb).rev() {
        if la >= i && &a[la - i..] == &b[..i] {
            return i;
        }
    }
    0
}

impl Helper {
    fn dfs(&mut self, i: usize, sup: String, st: u32) {
        let n = self.u.len();
        let mut tail = String::new();
        for j in 0..n {
            if st & (1 << j) != 0 {
                tail.push_str(&self.u[j]);
            }
        }
        let mut cand = sup.clone();
        cand.push_str(&tail);
        if cand.len() < self.res.len() {
            self.res = cand;
        }
        if st == 0 {
            return;
        }
        let mut has_follow = false;
        for j in 0..n {
            if st & (1 << j) != 0 && self.succ_mask[i] & (1 << j) != 0 {
                has_follow = true;
                break;
            }
        }
        if has_follow {
            for j in 0..n {
                if st & (1 << j) != 0 && self.succ_mask[i] & (1 << j) != 0 {
                    let mut ns = sup.clone();
                    ns.push_str(&self.u[j][self.ov[i][j]..]);
                    self.dfs(j, ns, st & !(1 << j));
                }
            }
        } else {
            for nex in 0..n {
                if st & (1 << nex) != 0 {
                    for j in 0..n {
                        if st & (1 << j) != 0 && j != nex && self.succ_mask[nex] & (1 << j) != 0 {
                            let mut ns = sup.clone();
                            ns.push_str(&self.u[nex]);
                            ns.push_str(&self.u[j][self.ov[nex][j]..]);
                            self.dfs(j, ns, st & !((1 << nex) | (1 << j)));
                        }
                    }
                }
            }
        }
    }
}

impl Solution {
    pub fn shortest_superstring(a: Vec<String>) -> String {
        let mut h = Helper { u: Vec::new(), ov: Vec::new(), succ_mask: Vec::new(), res: String::new() };
        // 去重，等价 set(A)
        for s in &a {
            if !h.u.contains(s) {
                h.u.push(s.clone());
            }
        }
        let n = h.u.len();
        h.ov = vec![vec![0usize; n]; n];
        h.succ_mask = vec![0u32; n];
        // 计算两两最大重叠，记录达到最大重叠的后继集合
        for i in 0..n {
            let mut best: i64 = -1;
            for j in 0..n {
                if i != j {
                    h.ov[i][j] = overlap(&h.u[i], &h.u[j]);
                    if (h.ov[i][j] as i64) > best {
                        best = h.ov[i][j] as i64;
                        h.succ_mask[i] = 1 << j;
                    } else if (h.ov[i][j] as i64) == best {
                        h.succ_mask[i] |= 1 << j;
                    }
                }
            }
        }
        for s in &a {
            h.res.push_str(s); // 初始上界：全部拼接
        }
        let full: u32 = (1u32 << n) - 1;
        for i in 0..n {
            h.dfs(i, h.u[i].clone(), full & !(1 << i));
        }
        h.res
    }
}
