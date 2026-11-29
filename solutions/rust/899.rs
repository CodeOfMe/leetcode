// 899. Orderly Queue
impl Solution {
    pub fn orderly_queue(s: String, k: i32) -> String {
        if k > 1 {
            // K>1 可任意重排，排序即可
            let mut v: Vec<char> = s.chars().collect();
            v.sort_unstable();
            return v.into_iter().collect();
        }
        // K==1：在所有旋转串中取字典序最小
        let mut res = s.clone();
        for i in 1..s.len() {
            // S[i:] + S[:i]
            let rot = format!("{}{}", &s[i..], &s[..i]);
            if rot < res {
                res = rot;
            }
        }
        res
    }
}
