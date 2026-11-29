// 927. Three Equal Parts
impl Solution {
    pub fn three_equal_parts(a: Vec<i32>) -> Vec<i32> {
        let n = a.len();
        let sm: i32 = a.iter().sum();
        if sm % 3 != 0 {
            return vec![-1, -1];
        }
        let t = (sm / 3) as usize;
        if t == 0 {
            return vec![0, n as i32 - 1];
        }

        // breaks: 先放 0 占位，再依次记录 1 的下标
        let mut breaks: Vec<usize> = vec![0];
        for i in 0..n {
            if a[i] == 1 {
                breaks.push(i);
            }
        }

        let i1 = breaks[1];
        let j1 = breaks[t];
        let i2 = breaks[t + 1];
        let j2 = breaks[2 * t];
        let i3 = breaks[2 * t + 1];
        let j3 = breaks[3 * t];

        // 三段长度必须一致（对应 Python 切片比较）
        if j1 - i1 != j2 - i2 || j2 - i2 != j3 - i3 {
            return vec![-1, -1];
        }
        // 三段 [i1,j1] [i2,j2] [i3,j3] 必须完全相等
        let l = j1 - i1;
        for d in 0..=l {
            if !(a[i1 + d] == a[i2 + d] && a[i2 + d] == a[i3 + d]) {
                return vec![-1, -1];
            }
        }
        if (i2 as i64) - (j1 as i64) < (n - j3) as i64 || (i3 as i64) - (j2 as i64) < (n - j3) as i64 {
            return vec![-1, -1];
        }
        vec![
            (j1 as i64 + n as i64 - j3 as i64 - 1) as i32,
            (j2 as i64 + n as i64 - j3 as i64) as i32,
        ]
    }
}
