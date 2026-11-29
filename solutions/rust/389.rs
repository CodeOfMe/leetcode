// 389. Find the Difference
impl Solution {
    // 统计 t 与 s 的字符计数差，多出来的那个字符计数为 1
    pub fn find_the_difference(s: String, t: String) -> char {
        let mut cnt = [0i32; 256];
        for b in t.bytes() {
            cnt[b as usize] += 1;
        }
        for b in s.bytes() {
            cnt[b as usize] -= 1;
        }
        for i in 0..256 {
            if cnt[i] > 0 {
                return (i as u8) as char;
            }
        }
        '?'
    }
}
