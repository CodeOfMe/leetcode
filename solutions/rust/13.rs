// 13. Roman to Integer
impl Solution {
    // 反向遍历：当前值小于后一位则减，否则加（初始后一位视为 'I'）
    fn val(c: char) -> i32 {
        match c {
            'M' => 1000,
            'D' => 500,
            'C' => 100,
            'L' => 50,
            'X' => 10,
            'V' => 5,
            _ => 1, // 'I'
        }
    }
    pub fn roman_to_int(s: String) -> i32 {
        let mut sm = 0;
        let mut pre = Self::val('I');
        for c in s.chars().rev() {
            let v = Self::val(c);
            if v < pre { sm -= v; } else { sm += v; }
            pre = v;
        }
        sm
    }
}
