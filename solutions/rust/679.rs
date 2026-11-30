// 679. 24 Game
impl Solution {
    // 忠实还原 Python 的 BFS：状态 a，a[0]=group1（NAN 表示 None），a[1]=group2，a[2..]=rest。
    pub fn judge_point_24(nums: Vec<i32>) -> bool {
        let n = nums.len();
        let nan = f64::NAN;
        let mut q: Vec<Vec<f64>> = Vec::new();
        for i in 0..n {
            let mut a = vec![nan; n + 1];
            a[1] = nums[i] as f64;
            let mut k = 2;
            for j in 0..n {
                if j != i {
                    a[k] = nums[j] as f64;
                    k += 1;
                }
            }
            q.push(a);
        }
        while !q.is_empty() {
            let mut newq: Vec<Vec<f64>> = Vec::new();
            for a in &q {
                let total = a.len();
                let r = total - 2;
                let g1 = a[0];
                let g2 = a[1];
                let has1 = !g1.is_nan();
                if r == 0 {
                    if has1 && g1 != 0.0 {
                        let cands = [g1 + g2, g1 - g2, g1 * g2, if g2 != 0.0 { g1 / g2 } else { 0.0 }];
                        for &res in &cands {
                            if res >= 23.999 && res <= 24.0001 {
                                return true;
                            }
                        }
                    }
                    if (!has1 || g1 == 0.0) && g2 >= 23.999 && g2 <= 24.0001 {
                        return true;
                    }
                }
                for i in 0..r {
                    let ri = a[2 + i];
                    let ng2 = [g2 + ri, g2 - ri, ri - g2, g2 * ri, g2 / ri];
                    for &v in &ng2 {
                        let mut b = vec![0.0; total - 1];
                        b[0] = g1;
                        b[1] = v;
                        let mut k = 2;
                        for j in 0..r {
                            if j != i {
                                b[k] = a[2 + j];
                                k += 1;
                            }
                        }
                        newq.push(b);
                    }
                    if g2 != 0.0 {
                        let mut b = vec![0.0; total - 1];
                        b[0] = g1;
                        b[1] = ri / g2;
                        let mut k = 2;
                        for j in 0..r {
                            if j != i {
                                b[k] = a[2 + j];
                                k += 1;
                            }
                        }
                        newq.push(b);
                    }
                    if has1 {
                        let ng1 = [g1 + g2, g1 - g2, g1 * g2];
                        for &v in &ng1 {
                            let mut b = vec![0.0; total - 1];
                            b[0] = v;
                            b[1] = ri;
                            let mut k = 2;
                            for j in 0..r {
                                if j != i {
                                    b[k] = a[2 + j];
                                    k += 1;
                                }
                            }
                            newq.push(b);
                        }
                        if g2 != 0.0 {
                            let mut b = vec![0.0; total - 1];
                            b[0] = g1 / g2;
                            b[1] = ri;
                            let mut k = 2;
                            for j in 0..r {
                                if j != i {
                                    b[k] = a[2 + j];
                                    k += 1;
                                }
                            }
                            newq.push(b);
                        }
                    } else {
                        let mut b = vec![0.0; total - 1];
                        b[0] = g2;
                        b[1] = ri;
                        let mut k = 2;
                        for j in 0..r {
                            if j != i {
                                b[k] = a[2 + j];
                                k += 1;
                            }
                        }
                        newq.push(b);
                    }
                }
            }
            q = newq;
        }
        false
    }
}
