// 799. Champagne Tower
impl Solution {
    pub fn champagne_tower(poured: i32, query_row: i32, query_glass: i32) -> f64 {
        // 模拟香槟金字塔的溢出过程，求某杯最终承载的香槟量。
        let qr = query_row as usize;
        let qg = query_glass as usize;
        let rows = qr + 1;
        // glasses[j][i] 注意：原 python 用 glasses[i][j]，i 为列、j 为行的子集，这里用 [row][col] 表达。
        let mut glasses = vec![vec![0.0f64; qr + 1]; rows];
        glasses[0][0] = poured as f64;

        for i in 1..rows {
            for j in 0..=i {
                // 左上方杯子溢出
                if j >= 1 && glasses[i - 1][j - 1] > 1.0 {
                    glasses[i][j] += (glasses[i - 1][j - 1] - 1.0) / 2.0;
                }
                // 右上方杯子溢出
                if j <= i - 1 && glasses[i - 1][j] > 1.0 {
                    glasses[i][j] += (glasses[i - 1][j] - 1.0) / 2.0;
                }
            }
        }

        if glasses[qr][qg] <= 1.0 {
            glasses[qr][qg]
        } else {
            1.0
        }
    }
}
