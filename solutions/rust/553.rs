// 553. Optimal Division
impl Solution {
    // 给定除法表达式，加括号使结果最大。规律：a/(b/c/d/...) 最大，故把除首元素外的全部包进括号
    pub fn optimal_division(nums: Vec<i32>) -> String {
        let n = nums.len();
        // 只有一个数字，直接返回其字符串形式
        if n == 1 {
            return nums[0].to_string();
        }
        // 两个数字，直接 a/b
        if n == 2 {
            return format!("{}/{}", nums[0], nums[1]);
        }
        // 长度大于 2：a/(b/c/d/...)
        let inner = nums[1..].iter().map(|x| x.to_string()).collect::<Vec<_>>().join("/");
        format!("{}/({})", nums[0], inner)
    }
}
