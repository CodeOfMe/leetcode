// 1054. Distant Barcodes
use std::collections::HashMap;

impl Solution {
    // Counter 频次，按 (频次, 值) 升序展开 ref；偶数位从尾部（高频）取，再奇数位。
    pub fn rearrange_barcodes(barcodes: Vec<i32>) -> Vec<i32> {
        let mut freq: HashMap<i32, usize> = HashMap::new();
        for &b in &barcodes {
            *freq.entry(b).or_insert(0) += 1;
        }
        let mut items: Vec<(usize, i32)> = freq.into_iter().map(|(v, c)| (c, v)).collect();
        items.sort_unstable(); // 按 (频次, 值) 升序，末尾是高频

        let mut ref_v: Vec<i32> = Vec::with_capacity(barcodes.len());
        for (cnt, val) in &items {
            for _ in 0..*cnt {
                ref_v.push(*val);
            }
        }

        let n = barcodes.len();
        let mut res = vec![0i32; n];
        let mut pos = ref_v.len();
        let mut i = 0usize;
        while i < n {
            pos -= 1;
            res[i] = ref_v[pos];
            i += 2;
        }
        let mut i = 1usize;
        while i < n {
            pos -= 1;
            res[i] = ref_v[pos];
            i += 2;
        }
        res
    }
}
