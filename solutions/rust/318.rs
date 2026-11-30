// 318. Maximum Product of Word Lengths
impl Solution {
    pub fn max_product(words: Vec<String>) -> i32 {
        // Each word is encoded as a 26-bit mask (bit k set if letter 'a'+k appears)
        let mut ws: Vec<(i32, usize)> = words
            .iter()
            .map(|w| {
                let mut mask: i32 = 0;
                for &b in w.as_bytes() {
                    mask |= 1 << (b - b'a');
                }
                (mask, w.len())
            })
            .collect();
        // Sort words by length descending
        ws.sort_by(|a, b| b.1.cmp(&a.1));

        let mut mx = 0i32;
        let n = ws.len();
        // Double loop over all possible word pairs
        for i in 0..n.saturating_sub(1) {
            for j in (i + 1)..n {
                let prod = (ws[i].1 * ws[j].1) as i32;
                // If the current product can't beat the best, break the inner loop
                if prod <= mx {
                    break;
                } else if ws[i].0 & ws[j].0 == 0 {
                    // If the two words share no common character, update the maximum product
                    mx = prod;
                }
            }
        }
        mx
    }
}
