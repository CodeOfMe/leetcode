// 423. 从英文中重建数字
impl Solution {
    pub fn original_digits(s: String) -> String {
        // 统计每个字母的出现次数
        let mut cnt = [0i32; 26];
        for &b in s.as_bytes() {
            cnt[(b - b'a') as usize] += 1;
        }
        let c = |ch: u8| cnt[(ch - b'a') as usize];
        let mut res = String::new();
        res += &"0".repeat(c(b'z') as usize);                                          // 0
        res += &"1".repeat((c(b'o') - c(b'z') - c(b'w') - c(b'u')) as usize);           // 1
        res += &"2".repeat(c(b'w') as usize);                                          // 2
        res += &"3".repeat((c(b'h') - c(b'g')) as usize);                               // 3
        res += &"4".repeat(c(b'u') as usize);                                          // 4
        res += &"5".repeat((c(b'f') - c(b'u')) as usize);                               // 5
        res += &"6".repeat(c(b'x') as usize);                                          // 6
        res += &"7".repeat((c(b's') - c(b'x')) as usize);                               // 7
        res += &"8".repeat(c(b'g') as usize);                                          // 8
        res += &"9".repeat((c(b'i') - c(b'x') - c(b'g') - c(b'f') + c(b'u')) as usize); // 9
        res
    }
}
