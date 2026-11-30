// 846. A Hand of Straights
use std::collections::BTreeMap;

impl Solution {
    // 贪心：排序后，每次以剩余最小牌为基数 base，尝试各扣掉一张 base..base+W-1。
    // 用多重集（值->剩余张数）实现，按升序处理每个仍有剩余的值。
    pub fn is_n_straight_hand(hand: Vec<i32>, w: i32) -> bool {
        if (hand.len() as i32) % w != 0 {
            return false;
        }
        let mut cnt: BTreeMap<i32, i32> = BTreeMap::new();
        for &v in &hand {
            *cnt.entry(v).or_insert(0) += 1;
        }
        let bases: Vec<i32> = cnt.keys().cloned().collect();
        for base in bases {
            let c = cnt[&base];
            if c == 0 {
                continue;
            }
            for k in 0..w {
                let have = *cnt.get(&(base + k)).unwrap_or(&0);
                if have < c {
                    return false;
                }
                cnt.insert(base + k, have - c);
            }
        }
        true
    }
}
