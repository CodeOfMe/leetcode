// 383. Ransom Note
impl Solution {
    // 统计 magazine 中每个字符的次数，逐个消耗 ransomNote 所需字符
    pub fn can_construct(ransom_note: String, magazine: String) -> bool {
        let mut cnt = [0i32; 256];
        for b in magazine.bytes() {
            cnt[b as usize] += 1;
        }
        for b in ransom_note.bytes() {
            if cnt[b as usize] > 0 {
                cnt[b as usize] -= 1;
            } else {
                return false;
            }
        }
        true
    }
}
