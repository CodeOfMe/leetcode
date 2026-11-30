// 393. UTF-8 Validation
impl Solution {
    pub fn valid_utf8(data: Vec<i32>) -> bool {
        // 将整数转换为 8 位二进制字符串，反转后方便从原始顺序处理
        let mut bytes: Vec<String> = Vec::new();
        for &seq in data.iter().rev() {
            let mut b = String::new();
            for bit in (0..8).rev() {
                b.push(if (seq >> bit) & 1 == 1 { '1' } else { '0' });
            }
            bytes.push(b);
        }

        // 检查剩余数据是否足够，且后续 i 个字节都是延续字节（以 "10" 开头）
        let rest = |bytes: &mut Vec<String>, i: usize| -> bool {
            if bytes.len() < i {
                return false;
            }
            for _ in 0..i {
                let s = bytes.pop().unwrap();
                if !s.starts_with("10") {
                    return false;
                }
            }
            true
        };

        while let Some(seq) = bytes.pop() {
            // 单字节情况：以 '0' 开头的二进制串直接跳过
            if seq.starts_with("0") {
                continue;
            }
            // 两字节序列：前缀为 "110"
            else if seq.starts_with("110") {
                if !rest(&mut bytes, 1) {
                    return false;
                }
            }
            // 三字节序列：前缀为 "1110"
            else if seq.starts_with("1110") {
                if !rest(&mut bytes, 2) {
                    return false;
                }
            }
            // 四字节序列：前缀为 "11110"
            else if seq.starts_with("11110") {
                if !rest(&mut bytes, 3) {
                    return false;
                }
            } else {
                return false;
            }
        }
        true
    }
}
