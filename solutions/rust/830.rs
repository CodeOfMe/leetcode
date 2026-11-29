// 830. Positions of Large Groups
impl Solution {
    pub fn large_group_positions(s: String) -> Vec<Vec<i32>> {
        let b = s.as_bytes();
        let n = b.len();
        let mut res: Vec<Vec<i32>> = Vec::new();
        let (mut l, mut r) = (0usize, 0usize);
        for i in 1..n {
            if b[i] == b[i - 1] {
                r += 1;
            } else if r - l >= 2 {
                // 此处 b[i]!=b[i-1] 必然成立
                res.push(vec![l as i32, r as i32]);
            }
            if b[i] != b[i - 1] {
                // 重置左右指针
                l = i;
                r = i;
            }
        }
        res
    }
}
