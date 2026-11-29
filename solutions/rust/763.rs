// 763. Partition Labels
impl Solution {
    // 忠实还原 Python 思路：每次找最小的 i，使前缀 S[:i] 的字符集与剩余 S[i:] 的字符集无交集。
    pub fn partition_labels(s: String) -> Vec<i32> {
        let b = s.as_bytes();
        let n = b.len();
        let mut sizes: Vec<i32> = Vec::new();
        let mut start = 0;
        while start < n {
            let mut i = 1;
            loop {
                let mut seen = [false; 26];
                let mut overlap = false;
                for k in start..start + i {
                    seen[(b[k] - b'a') as usize] = true;
                }
                for k in start + i..n {
                    if seen[(b[k] - b'a') as usize] {
                        overlap = true;
                        break;
                    }
                }
                if !overlap {
                    break;
                }
                i += 1;
            }
            sizes.push(i as i32);
            start += i;
        }
        sizes
    }
}
