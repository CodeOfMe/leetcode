// 227. Basic Calculator II
impl Solution {
    // 注：python3/227.py 原文件存在运行时错误（num 未初始化等），
    // 这里按其结构意图忠实移植：栈保存数字，* / 立即结算，最后对栈求和。
    pub fn calculate(s: String) -> i32 {
        let mut st: Vec<i64> = Vec::new();
        let mut num: i64 = 0;
        let mut op: u8 = b'+'; // 上一个运算符
        let bytes = s.as_bytes();
        let n = bytes.len();
        for i in 0..=n {
            let c = if i < n { bytes[i] } else { b'+' };
            if c >= b'0' && c <= b'9' {
                num = num * 10 + (c - b'0') as i64;
            } else if c != b' ' {
                // 用上一个运算符把 num 压栈（* / 立即结算）
                match op {
                    b'+' => st.push(num),
                    b'-' => st.push(-num),
                    b'*' => {
                        let top = st.pop().unwrap();
                        st.push(top * num);
                    }
                    _ => {
                        let top = st.pop().unwrap();
                        st.push(top / num); // 整除向零截断
                    }
                }
                num = 0;
                op = c;
            }
        }
        st.iter().sum::<i64>() as i32
    }
}
