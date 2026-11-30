// 438. Find All Anagrams in a String
// 滑动窗口：维护窗口内字符计数，与 p 的计数比较，相等即找到一个异位词起点。
impl Solution {
    pub fn find_anagrams(s: String, p: String) -> Vec<i32> {
        let out: Vec<i32> = Vec::new();
        let sb = s.as_bytes();
        let pb = p.as_bytes();
        let (n, m) = (sb.len(), pb.len());
        let mut s_counter = [0i32; 26];
        let mut p_counter = [0i32; 26];
        // 初始窗口为 s[:m-1]
        for i in 0..m.min(m - 1).min(n) {
            s_counter[(sb[i] - b'a') as usize] += 1;
        }
        for i in 0..m {
            p_counter[(pb[i] - b'a') as usize] += 1;
        }
        let mut out = out;
        for i in (m - 1)..n {
            s_counter[(sb[i] - b'a') as usize] += 1;
            if s_counter == p_counter {
                out.push((i - m + 1) as i32);
            }
            // 移除窗口最左字符，保持窗口大小不变
            s_counter[(sb[i - m + 1] - b'a') as usize] -= 1;
        }
        out
    }
}
