// 977. Squares of a Sorted Array
impl Solution {
    pub fn sorted_squares(a: Vec<i32>) -> Vec<i32> {
        // 每个元素平方后排序
        let mut res: Vec<i32> = a.iter().map(|x| x * x).collect();
        res.sort_unstable();
        res
    }
}
