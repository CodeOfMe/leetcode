// 788. Rotated Digits
impl Solution {
    // 统计 [1,N] 中旋转 180 度后变成不同有效数字的个数
    pub fn rotated_digits(n: i32) -> i32 {
        let mut res = 0;
        for i in 1..=n {
            let i_str = i.to_string();
            let mut tmp = String::new();
            let mut check_flag = true;
            // 逐字符检查并旋转：3/4/7 不可旋转；0/1/8 不变；2<->5, 6<->9
            for c in i_str.chars() {
                match c {
                    '3' | '4' | '7' => { check_flag = false; break; }
                    '0' | '1' | '8' => tmp.push(c),
                    '2' => tmp.push('5'),
                    '5' => tmp.push('2'),
                    '6' => tmp.push('9'),
                    '9' => tmp.push('6'),
                    _ => {}
                }
            }
            // 全部可旋转且旋转后与原数字不同才计数
            if check_flag && i_str != tmp {
                res += 1;
            }
        }
        res
    }
}
