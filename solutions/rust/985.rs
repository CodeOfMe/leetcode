// 985. Sum of Even Numbers After Queries
impl Solution {
    pub fn sum_even_after_queries(mut a: Vec<i32>, queries: Vec<Vec<i32>>) -> Vec<i32> {
        let mut even_sum: i32 = a.iter().filter(|&&x| x % 2 == 0).sum();
        let mut res = Vec::with_capacity(queries.len());
        for q in &queries {
            let (val, ind) = (q[0], q[1] as usize);
            if a[ind] % 2 == 0 {
                even_sum -= a[ind];
            }
            a[ind] += val;
            if a[ind] % 2 == 0 {
                even_sum += a[ind];
            }
            res.push(even_sum);
        }
        res
    }
}
