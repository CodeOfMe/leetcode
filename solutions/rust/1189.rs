// 1189. Maximum Number of Balloons
impl Solution {
    // 统计各关键字符出现次数，除以 "balloon" 中对应字符数量，取最小值
    pub fn max_number_of_balloons(text: String) -> i32 {
        let mut cnt = [0i32; 26];
        for b in text.bytes() {
            cnt[(b - b'a') as usize] += 1;
        }
        // "ballo" 对应 'b','a','l','o' 在 "balloon" 中的次数：1,1,2,2
        let mut res = cnt[(b'b' - b'a') as usize];
        res = res.min(cnt[(b'a' - b'a') as usize]);
        res = res.min(cnt[(b'l' - b'a') as usize] / 2);
        res = res.min(cnt[(b'o' - b'a') as usize] / 2);
        res = res.min(cnt[(b'n' - b'a') as usize]);
        res
    }
}
