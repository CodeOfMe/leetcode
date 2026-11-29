// 914. X of a Kind in a Deck of Cards
use std::collections::HashMap;

impl Solution {
    fn gcd(a: i32, b: i32) -> i32 {
        let (mut a, mut b) = (a, b);
        while b != 0 { let t = a % b; a = b; b = t; }
        a
    }

    pub fn has_groups_size_x(deck: Vec<i32>) -> bool {
        // 统计每张牌的数量，再对所有数量求最大公约数，只要 GCD >= 2 就能分组
        let mut cnt: HashMap<i32, i32> = HashMap::new();
        for v in deck { *cnt.entry(v).or_insert(0) += 1; }
        let mut g = 0;
        for &c in cnt.values() { g = Self::gcd(g, c); }
        g != 1
    }
}
