// 131. Palindrome Partitioning

impl Solution {
    // 判断字符串是否回文
    fn is_pal(s: &str) -> bool {
        let v: Vec<char> = s.chars().collect();
        let (mut l, mut r) = (0usize, v.len());
        if r == 0 {
            return true;
        }
        r -= 1;
        while l < r {
            if v[l] != v[r] {
                return false;
            }
            l += 1;
            r -= 1;
        }
        true
    }

    // 忠实移植 Python 的增量构造：q 初始 [[s[0]]]，逐字符扩展
    pub fn partition(s: String) -> Vec<Vec<String>> {
        let chars: Vec<char> = s.chars().collect();
        let n = chars.len();
        let mut q: Vec<Vec<String>> = vec![vec![chars[0].to_string()]];

        for i in 1..n {
            let mut newq: Vec<Vec<String>> = Vec::new();
            for arr in q.into_iter() {
                let last = arr[arr.len() - 1].clone();
                let cur = format!("{}{}", last, chars[i]);
                // 未到末尾，或 cur 本身回文，则把最后一段合并进 cur
                if i < n - 1 || Self::is_pal(&cur) {
                    let mut t = arr[..arr.len() - 1].to_vec();
                    t.push(cur.clone());
                    newq.push(t);
                }
                // 最后一段本身回文，则单独成一项
                if Self::is_pal(&last) {
                    let mut t = arr.clone();
                    t.push(chars[i].to_string());
                    newq.push(t);
                }
            }
            q = newq;
        }
        q
    }
}
