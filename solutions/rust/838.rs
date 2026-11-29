// 838. Push Dominoes
impl Solution {
    pub fn push_dominoes(dominoes: String) -> String {
        let d = dominoes.as_bytes();
        let n = d.len();
        // l[i]: 到右侧最近 L 的距离（中间无 R）；r[i]: 到左侧最近 R 的距离
        let mut l = vec![-1i32; n];
        let mut r = vec![-1i32; n];
        let mut pre_r = -1i32;
        for i in 0..n {
            if d[i] == b'.' && pre_r != -1 {
                r[i] = i as i32 - pre_r;
            } else if d[i] == b'R' {
                pre_r = i as i32;
            } else if d[i] == b'L' {
                pre_r = -1;
            }
        }
        let mut pre_l = -1i32;
        for i in (0..n).rev() {
            if d[i] == b'.' && pre_l != -1 {
                l[i] = pre_l - i as i32;
            } else if d[i] == b'L' {
                pre_l = i as i32;
            } else if d[i] == b'R' {
                pre_l = -1;
            }
        }
        let mut out: Vec<u8> = Vec::with_capacity(n);
        for i in 0..n {
            if d[i] == b'L' || d[i] == b'R' {
                out.push(d[i]);
            } else if l[i] != -1 && r[i] != -1 {
                if l[i] < r[i] {
                    out.push(b'L');
                } else if r[i] < l[i] {
                    out.push(b'R');
                } else {
                    out.push(b'.');
                }
            } else if l[i] != -1 {
                out.push(b'L');
            } else if r[i] != -1 {
                out.push(b'R');
            } else {
                out.push(b'.');
            }
        }
        String::from_utf8(out).unwrap()
    }
}
