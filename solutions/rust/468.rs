// 468. Validate IP Address

// 按分隔符切分，保留空片段（与 Python split 行为一致）
fn split(s: &str, delim: char) -> Vec<String> {
    s.split(delim).map(|x| x.to_string()).collect()
}

fn is_digit(c: char) -> bool { c >= '0' && c <= '9' }
fn is_hex(c: char) -> bool {
    (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')
}

// IPv4 片段：首字符为数字，整体可解析为 <256 的整数，且无前导零（除非就是 "0"）
fn valid_v4(num: &str) -> bool {
    let bytes = num.as_bytes();
    if bytes.is_empty() {
        return false;
    }
    if !is_digit(num.chars().next().unwrap()) {
        return false;
    }
    let mut val: i64 = 0;
    for &c in bytes {
        if !is_digit(c as char) {
            return false;
        }
        val = val * 10 + (c - b'0') as i64;
        if val >= 256 {
            return false;
        }
    }
    // 以 '0' 开头但不等于 "0" 视为无效
    if !(bytes[0] != b'0' || num == "0") {
        return false;
    }
    true
}

// IPv6 片段：首字符为十六进制，整体可解析为 [0,65536) 的十六进制整数，长度 <= 4
fn valid_v6(num: &str) -> bool {
    let bytes = num.as_bytes();
    if bytes.is_empty() {
        return false;
    }
    if !is_hex(num.chars().next().unwrap()) {
        return false;
    }
    if bytes.len() > 4 {
        return false;
    }
    let mut val: i64 = 0;
    for &c in bytes {
        let d: i64 = match c {
            b'0'..=b'9' => (c - b'0') as i64,
            b'a'..=b'f' => (c - b'a') as i64 + 10,
            b'A'..=b'F' => (c - b'A') as i64 + 10,
            _ => return false,
        };
        val = val * 16 + d;
    }
    val >= 0 && val < 65536
}

impl Solution {
    pub fn valid_ip_address(ip: String) -> String {
        let ip4 = split(&ip, '.');
        if ip4.len() == 4 {
            for num in &ip4 {
                if !valid_v4(num) {
                    return "Neither".to_string();
                }
            }
            return "IPv4".to_string();
        }
        let ip6 = split(&ip, ':');
        if ip6.len() == 8 {
            for num in &ip6 {
                if !valid_v6(num) {
                    return "Neither".to_string();
                }
            }
            return "IPv6".to_string();
        }
        "Neither".to_string()
    }
}
