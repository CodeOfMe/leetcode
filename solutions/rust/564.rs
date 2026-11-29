// 564. Find the Closest Palindrome
impl Solution {
    // 构造 start + reverse(start[:-1] 或 start) 形式的回文候选
    fn build_pal(start: i64, k: usize) -> String {
        let start_str = start.to_string();
        let mut out = start_str.clone();
        // 奇数长度去掉末位再镜像，偶数长度直接镜像整个前缀
        let mirror_from = if k % 2 == 1 { start_str.len() - 1 } else { start_str.len() };
        for i in (0..mirror_from).rev() {
            out.push(start_str.as_bytes()[i] as char);
        }
        out
    }

    fn pow10(k: usize) -> i64 {
        let mut r = 1i64;
        for _ in 0..k {
            r *= 10;
        }
        r
    }

    // 生成候选回文数：长度相同（由前缀 +/-1 构造）与长度 +/-1（10^k +/-1），
    // 取与原数差最小者；差相同取更小的候选
    pub fn nearest_palindromic(s: String) -> String {
        let k = s.len();
        let orig: i64 = s.parse().unwrap();
        let mut candidates: Vec<String> = Vec::new();
        // 基本候选：10^(K-1) 与 10^K 各 +/-1
        for &kk in &[k - 1, k] {
            let p = Self::pow10(kk);
            candidates.push((p - 1).to_string());
            candidates.push((p + 1).to_string());
        }
        // 前缀候选：前 (K+1)/2 位构成的整数 P，取 P-1, P, P+1 构造回文
        let p: i64 = s[..(k + 1) / 2].parse().unwrap();
        for &start in &[p - 1, p, p + 1] {
            candidates.push(Self::build_pal(start, k));
        }

        let mut ans: Option<String> = None;
        let mut ans_val = 0i64;
        let mut ans_delta = 0i64;
        for cand in candidates {
            if cand == s {
                continue; // 排除与原数相同
            }
            if cand.starts_with("00") {
                continue; // 排除非法前导零
            }
            let val: i64 = cand.parse().unwrap();
            let delta = (orig - val).abs();
            if ans.is_none() || delta < ans_delta || (delta == ans_delta && val < ans_val) {
                ans_val = val;
                ans_delta = delta;
                ans = Some(cand);
            }
        }
        ans.unwrap()
    }
}
