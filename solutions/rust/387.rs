// 387. First Unique Character in a String
impl Solution {
    // 统计每个字符出现次数，第二次遍历找第一个计数为 1 的索引
    pub fn first_uniq_char(s: String) -> i32 {
        let mut cnt = [0i32; 256];
        for b in s.bytes() {
            cnt[b as usize] += 1;
        }
        for (i, b) in s.bytes().enumerate() {
            if cnt[b as usize] == 1 {
                return i as i32;
            }
        }
        -1
    }
}
