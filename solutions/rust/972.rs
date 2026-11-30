// 972. Equal Rational Numbers
impl Solution {
    fn parse(s: &str) -> f64 {
        let mut s = s.to_string();
        if let Some(i) = s.find('(') {
            let rep: String = s[i + 1..s.len() - 1].to_string();
            let mut expanded: String = s[..i].to_string();
            for _ in 0..20 {
                expanded.push_str(&rep);
            }
            s = expanded;
        }
        let first: String = s.chars().take(20).collect();
        first.parse::<f64>().unwrap_or(0.0)
    }

    pub fn is_rational_equal(s: String, t: String) -> bool {
        Self::parse(&s) == Self::parse(&t)
    }
}
