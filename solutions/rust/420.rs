// 420. 强密码检验器
impl Solution {
    pub fn strong_password_checker(s: String) -> i32 {
        let b = s.as_bytes();
        let n = b.len() as i32;
        // 计算缺失的类型数量
        let mut missing_type = 3;
        let mut has_lower = false;
        let mut has_upper = false;
        let mut has_digit = false;
        for &c in b {
            if c >= b'a' && c <= b'z' {
                has_lower = true;
            }
            if c >= b'A' && c <= b'Z' {
                has_upper = true;
            }
            if c >= b'0' && c <= b'9' {
                has_digit = true;
            }
        }
        if has_lower {
            missing_type -= 1;
        }
        if has_upper {
            missing_type -= 1;
        }
        if has_digit {
            missing_type -= 1;
        }

        let mut change = 0;
        let (mut one, mut two) = (0, 0);
        let mut p = 2usize;
        while (p as i32) < n {
            if b[p] == b[p - 1] && b[p] == b[p - 2] {
                let mut length = 2;
                while (p as i32) < n && b[p] == b[p - 1] {
                    length += 1;
                    p += 1;
                }
                change += length / 3;
                if length % 3 == 0 {
                    one += 1;
                } else if length % 3 == 1 {
                    two += 1;
                }
            } else {
                p += 1;
            }
        }

        if n < 6 {
            missing_type.max(6 - n)
        } else if n <= 20 {
            missing_type.max(change)
        } else {
            let delete = n - 20;
            change -= delete.min(one);
            change -= (delete - one).max(0).min(two * 2) / 2;
            change -= (delete - one - 2 * two).max(0) / 3;
            delete + missing_type.max(change)
        }
    }
}
