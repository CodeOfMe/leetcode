// 1200. Minimum Absolute Difference
impl Solution {
    // 排序后求相邻元素最小绝对差，返回所有达到该差值的相邻对
    pub fn minimum_abs_difference(mut arr: Vec<i32>) -> Vec<Vec<i32>> {
        arr.sort_unstable();
        let mut mn = i32::MAX;
        for i in 0..arr.len() - 1 {
            mn = mn.min(arr[i + 1] - arr[i]);
        }
        let mut res = Vec::new();
        for i in 0..arr.len() - 1 {
            if arr[i + 1] - arr[i] == mn {
                res.push(vec![arr[i], arr[i + 1]]);
            }
        }
        res
    }
}
