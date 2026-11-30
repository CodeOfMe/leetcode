// 224. Basic Calculator
impl Solution {
    pub fn calculate(s: String) -> i32 {
        // 栈里既存数字也存操作符，用 (is_op, val) 表示
        let b = s.as_bytes();
        let n = b.len();
        let mut st: Vec<(bool, i32)> = Vec::new();
        let calc = |n2: i32, op: i32, n1: i32| -> i32 {
            if op == b'+' as i32 {
                n1 + n2
            } else {
                n1 - n2
            }
        };

        let mut i: usize = 0;
        let mut num: i32 = 0;
        while i < n {
            let mut j = i;
            // 将连续的数字转换为整数并记录位置
            while j < n && b[j].is_ascii_digit() {
                num = num * 10 + (b[j] - b'0') as i32;
                j += 1;
            }

            if i != j {
                // 解析了一个数字：若栈非空且前一个字符不是 '('，则合并
                if !st.is_empty() && b[i - 1] != b'(' {
                    let op = st.pop().unwrap().1;   // 操作符
                    let n1 = st.pop().unwrap().1;   // 左操作数
                    st.push((false, calc(num, op, n1)));
                } else {
                    st.push((false, num));
                }
                num = 0;
                j = j - 1;
            } else if b[i] == b'+' || b[i] == b'-' {
                // 遇到加减号，直接压入栈中
                st.push((true, b[i] as i32));
            } else if b[i] == b')' && st.len() > 1 {
                // 遇到右括号：弹出 右操作数 / 操作符 / 左操作数 进行计算
                let n2 = st.pop().unwrap().1;
                let op = st.pop().unwrap().1;
                let n1 = st.pop().unwrap().1;
                st.push((false, calc(n2, op, n1)));
            }

            i = j + 1;
        }

        st.pop().unwrap().1   // 最终结果在栈顶
    }
}
