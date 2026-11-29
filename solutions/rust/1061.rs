// 1061. Lexicographically Smallest Equivalent String
impl Solution {
    // 并查集：root 返回给定字符对应的最小等价类代表字母
    fn root(parent: &mut Vec<i32>, c: usize) -> usize {
        if parent[c] == c as i32 {
            c
        } else {
            let p = parent[c] as usize;
            Self::root(parent, p)
        }
    }

    pub fn smallest_equivalent_string(a: String, b: String, s: String) -> String {
        // 初始化每个小写字母为其自身父节点
        let mut parent: Vec<i32> = (0..26).map(|i| i as i32).collect();

        let ab = a.as_bytes();
        let bb = b.as_bytes();
        // 遍历字符串 A 和 B，合并它们对应的等价类
        for k in 0..ab.len() {
            let p1 = Self::root(&mut parent, (ab[k] - b'a') as usize);
            let p2 = Self::root(&mut parent, (bb[k] - b'a') as usize);
            if p1 <= p2 {
                parent[p2] = p1 as i32; // 较大等价类的根指向较小等价类的根
            } else {
                parent[p1] = p2 as i32;
            }
        }

        // 遍历字符串 S，返回每个字符对应的最小等价类代表字母构成的新字符串
        let mut out = String::new();
        for &ch in s.as_bytes() {
            let r = Self::root(&mut parent, (ch - b'a') as usize);
            out.push((r as u8 + b'a') as char);
        }
        out
    }
}
