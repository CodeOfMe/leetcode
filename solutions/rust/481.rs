// 481. Magical String
impl Solution {
    // 魔数串：初始 s="1"，two 交替决定追加 2 或 1；按 s[i] 决定追加个数，统计 1 的个数 cnt
    pub fn magical_string(n: i32) -> i32 {
        if n <= 0 {
            return 0;
        }
        let n = n as usize;
        let mut cnt = 0i32;
        let mut s: Vec<u8> = vec![b'1'];
        let mut two = true;
        for i in 0..n - 1 {
            if s[i] == b'1' {
                cnt += 1;
                s.push(if two { b'2' } else { b'1' });
            } else {
                s.push(if two { b'2' } else { b'1' });
                s.push(if two { b'2' } else { b'1' });
            }
            two = !two;
        }
        if n != 1 { cnt } else { 1 }
    }
}
