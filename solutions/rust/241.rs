// 241. Different Ways to Add Parentheses
impl Solution {
    // 根据操作符执行加/减/乘运算
    fn calc(l: i32, op: u8, r: i32) -> i32 {
        match op {
            b'+' => l + r,
            b'-' => l - r,
            _ => l * r,
        }
    }

    pub fn diff_ways_to_compute(input: String) -> Vec<i32> {
        let bytes = input.as_bytes();
        // 如果输入是一个数字，直接返回该数字
        if !bytes.is_empty() && bytes.iter().all(|c| c.is_ascii_digit()) {
            return vec![input.parse::<i32>().unwrap()];
        }

        let mut res: Vec<i32> = Vec::new();
        for i in 0..bytes.len() {
            let op = bytes[i];
            if op == b'+' || op == b'-' || op == b'*' {
                // 分别递归计算左右子表达式的所有可能结果
                let l = Self::diff_ways_to_compute(input[..i].to_string());
                let r = Self::diff_ways_to_compute(input[i + 1..].to_string());
                // 将当前运算符应用到所有组合的结果中
                for &j in &l {
                    for &k in &r {
                        res.push(Self::calc(j, op, k));
                    }
                }
            }
        }
        res
    }
}
