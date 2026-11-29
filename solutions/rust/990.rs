// 990. Satisfiability of Equality Equations
impl Solution {
    // 带路径压缩的并查集 find
    fn find(parent: &mut Vec<u8>, c: u8) -> u8 {
        let idx = (c - b'a') as usize;
        if parent[idx] != c {
            let p = parent[idx];
            let r = Self::find(parent, p);
            parent[idx] = r;
        }
        parent[idx]
    }

    pub fn equations_possible(equations: Vec<String>) -> bool {
        let mut parent: Vec<u8> = (0..26).map(|i| b'a' + i).collect();
        // 先合并等号约束
        for eq in &equations {
            let b = eq.as_bytes();
            if b[1] == b'=' {
                let rx = Self::find(&mut parent, b[0]);
                let ry = Self::find(&mut parent, *b.last().unwrap());
                parent[(rx - b'a') as usize] = ry;
            }
        }
        // 再检查非等号约束
        for eq in &equations {
            let b = eq.as_bytes();
            if b[1] == b'!' {
                if Self::find(&mut parent, b[0]) == Self::find(&mut parent, *b.last().unwrap()) {
                    return false;
                }
            }
        }
        true
    }
}
