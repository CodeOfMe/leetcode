// 1156. Swap For Longest Repeated Character Substring
impl Solution {
    pub fn max_rep_opt1(text: String) -> i32 {
        let b = text.as_bytes();
        let mut count = [0i32; 26];
        for &c in b {
            count[(c - b'a') as usize] += 1;
        }
        // 分组 (字符下标, 连续长度)
        let mut gc: Vec<usize> = Vec::new();
        let mut gk: Vec<i32> = Vec::new();
        let mut i = 0usize;
        while i < b.len() {
            let mut j = i;
            while j < b.len() && b[j] == b[i] {
                j += 1;
            }
            gc.push((b[i] - b'a') as usize);
            gk.push((j - i) as i32);
            i = j;
        }
        let mut res = 0;
        for i in 0..gc.len() {
            let v = (gk[i] + 1).min(count[gc[i]]);
            if v > res {
                res = v;
            }
        }
        let mut i = 1usize;
        while i + 1 < gc.len() {
            if gc[i - 1] == gc[i + 1] && gk[i] == 1 {
                let v = (gk[i - 1] + gk[i + 1] + 1).min(count[gc[i + 1]]);
                if v > res {
                    res = v;
                }
            }
            i += 1;
        }
        res
    }
}
