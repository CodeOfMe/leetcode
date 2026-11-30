// 936. Stamping The Sequence
impl Solution {
    // 检查 s 窗口能否被 stamp 覆盖：'*' 跳过，其余必须相等，且至少一个真实匹配
    fn okay(s: &[u8], stamp: &[u8]) -> bool {
        let mut ret = false;
        for i in 0..stamp.len() {
            let c1 = s[i];
            let c2 = stamp[i];
            if c1 == b'*' { continue; }
            else if c1 != c2 { return false; }
            else { ret = true; }
        }
        ret
    }

    pub fn moves_to_stamp(stamp: String, target: String) -> Vec<i32> {
        // 反向前向：每次找一个能与目标匹配的 stamp 窗口，将覆盖位置标 '*'
        let stamp = stamp.into_bytes();
        let mut t = target.into_bytes();
        let n = t.len();
        let m = stamp.len();
        let mut move_ = 0usize;
        let mx = 10 * n;
        let mut arr: Vec<i32> = Vec::new();
        while move_ < mx {
            let pre = move_;
            for i in 0..=(n - m) {
                if Self::okay(&t[i..i+m], &stamp) {
                    move_ += 1;
                    arr.push(i as i32);
                    for k in 0..m { t[i+k] = b'*'; }
                }
            }
            if t.iter().all(|&c| c == b'*') {
                // Python 是 arr = [i] + arr 头插；这里整体反转等价
                arr.reverse();
                return arr;
            }
            if move_ == pre { break; }
        }
        vec![]
    }
}
