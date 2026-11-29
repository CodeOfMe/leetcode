// 1237. Find Positive Integer Solution for a Given Equation

// LeetCode 会提供 CustomFunction；这里给出最小自洽定义以便单文件编译
pub struct CustomFunction;
impl CustomFunction {
    pub fn f(&self, _x: i32, _y: i32) -> i32 { 0 }
}

impl Solution {
    pub fn print_moves(customfunction: &CustomFunction, z: i32) -> Vec<Vec<i32>> {
        let mut out: Vec<Vec<i32>> = Vec::new();
        // 忠实还原 Python 的暴力枚举：对所有 (i, j) 1..z 检查 f(i, j) == z
        for i in 1..=z {
            for j in 1..=z {
                if customfunction.f(i, j) == z {
                    out.push(vec![i, j]);
                }
            }
        }
        out
    }
}
