// 640. 求解方程
impl Solution {
    // 计算表达式 eq 中 x 的系数与常数项，返回 (x系数, 常数项)
    fn calc(eq: &str) -> (i64, i64) {
        let mut sm_x: i64 = 0;
        let mut sm_num: i64 = 0;
        let mut add = true; // 当前项符号
        let mut num: i64 = 0;
        let mut has_num = false;
        for ch in eq.chars() {
            if ch >= '0' && ch <= '9' {
                num = num * 10 + (ch as i64 - '0' as i64);
                has_num = true;
            } else if ch == 'x' {
                if has_num {
                    sm_x += if add { num } else { -num };
                } else {
                    sm_x += if add { 1 } else { -1 };
                }
                num = 0;
                has_num = false;
            } else {
                // '+' 或 '-'
                if has_num {
                    sm_num += if add { num } else { -num };
                }
                num = 0;
                has_num = false;
                add = ch == '+';
            }
        }
        (sm_x, sm_num)
    }

    // 求解一元一次方程
    pub fn solve_equation(equation: String) -> String {
        let parts: Vec<&str> = equation.split('=').collect();
        let (lx, lnum) = Self::calc(parts[0]);
        let (rx, rnum) = Self::calc(parts[1]);

        if lx == rx {
            if lnum != rnum {
                return "No solution".to_string();
            }
            return "Infinite solutions".to_string();
        }
        // 方程保证整除，整除截断与 Python floor 结果一致
        format!("x={}", (lnum - rnum) / (rx - lx))
    }
}
