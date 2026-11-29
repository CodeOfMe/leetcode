// 78. Subsets
impl Solution {
    pub fn subsets(nums: Vec<i32>) -> Vec<Vec<i32>> {
        let mut res: Vec<Vec<i32>> = vec![vec![]];
        for num in nums {
            let sz = res.len();
            for i in 0..sz {
                let mut t = res[i].clone();
                t.push(num);
                res.push(t);
            }
        }
        res
    }
}
