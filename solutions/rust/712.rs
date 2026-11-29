// 712. Minimum ASCII Delete Sum for Two Strings
impl Solution {
    pub fn minimum_delete_sum(s1: String, s2: String) -> i32 {
        let a: Vec<u8> = s1.into_bytes();
        let b: Vec<u8> = s2.into_bytes();
        let l1 = a.len() + 1;
        let l2 = b.len() + 1;
        let mut d = vec![vec![0i32; l2]; l1];
        for i in 1..l1 {
            for j in 1..l2 {
                let c1 = a[i - 1] as i32;
                let c2 = b[j - 1] as i32;
                if a[i - 1] == b[j - 1] {
                    d[i][j] = d[i - 1][j - 1];
                } else {
                    d[i][j] = std::cmp::min(
                        std::cmp::min(d[i - 1][j] + c1, d[i][j - 1] + c2),
                        d[i - 1][j - 1] + c1 + c2,
                    );
                }
            }
        }
        d[l1 - 1][l2 - 1]
    }
}
