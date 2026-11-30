// 969. Pancake Sorting
impl Solution {
    pub fn pancake_sort(mut a: Vec<i32>) -> Vec<i32> {
        let mut res: Vec<i32> = Vec::new();
        let mut n = a.len();
        for x in (2..=n as i32).rev() {
            let i = a.iter().position(|&v| v == x).unwrap();
            res.push(i as i32 + 1);
            res.push(x);
            let mut tmp: Vec<i32> = Vec::new();
            // A[:i:-1]
            for k in (i + 1..n).rev() {
                tmp.push(a[k]);
            }
            // A[:i]
            for k in 0..i {
                tmp.push(a[k]);
            }
            a = tmp;
            n = a.len();
        }
        res
    }
}
