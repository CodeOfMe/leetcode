// 765. Couples Holding Hands
impl Solution {
    // 贪心：遍历每对座位 (i, i+1)。若 i 处的人与其伴侣不在 i+1，
    // 就把伴侣换到 i+1，并把原来 i+1 处的人放到伴侣旧位置，交换计数加一。
    pub fn min_swaps_couples(mut row: Vec<i32>) -> i32 {
        let n = row.len();
        let mut index = vec![0i32; n];
        for i in 0..n {
            index[row[i] as usize] = i as i32;
        }

        let mut res = 0;
        let mut i = 0;
        while i + 1 < n {
            let partner = if row[i] % 2 == 0 { row[i] + 1 } else { row[i] - 1 };
            if row[i + 1] != partner {
                let f = row[i + 1];
                let pos = index[partner as usize] as usize;
                row[i + 1] = partner;
                row[pos] = f;
                index[partner as usize] = (i + 1) as i32;
                index[f as usize] = pos as i32;
                res += 1;
            }
            i += 2;
        }
        res
    }
}
