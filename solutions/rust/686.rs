// 686. Repeated String Match
impl Solution {
    pub fn repeated_string_match(a: String, b: String) -> i32 {
        let la = a.chars().count() as i32;
        let lb = b.chars().count() as i32;
        // 从 1 到 lb/la+2，检查 b 是否是 a 重复 i 次的子串
        let max_cnt = 2 + lb / la;
        for i in 1..=max_cnt {
            let cur: String = a.repeat(i as usize);
            if cur.contains(&b) {
                return i;
            }
        }
        -1
    }
}
