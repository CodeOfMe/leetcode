// 335. Self Crossing
impl Solution {
    pub fn is_self_crossing(x: Vec<i32>) -> bool {
        // 判断路径是否会自相交；b,c,d,e,f 滚动记录前几段长度
        let (mut b, mut c, mut d, mut e, mut f): (i32, i32, i32, i32, i32) = (0, 0, 0, 0, 0);
        for a in x {
            if d >= b && b > 0 {
                if a >= c {
                    return true;
                }
                if a >= c - e && c - e >= 0 && f >= d - b {
                    return true;
                }
            }
            let (nb, nc, nd, ne, nf) = (a, b, c, d, e);
            b = nb; c = nc; d = nd; e = ne; f = nf;
        }
        false
    }
}
