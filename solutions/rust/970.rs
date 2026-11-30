// 970. Powerful Integers
impl Solution {
    pub fn powerful_integers(x: i32, y: i32, bound: i32) -> Vec<i32> {
        let mut res: Vec<i32> = Vec::new();
        let mut px: i64 = 1;
        while px <= bound as i64 {
            let mut py: i64 = 1;
            while px + py <= bound as i64 {
                let v = (px + py) as i32;
                if !res.contains(&v) {
                    res.push(v);
                }
                py *= y as i64;
                if y == 1 {
                    break;
                }
            }
            px *= x as i64;
            if x == 1 {
                break;
            }
        }
        res.sort_unstable();
        res
    }
}
