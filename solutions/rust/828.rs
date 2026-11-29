// 828. Count Unique Characters of All Substrings of a Given String
impl Solution {
    pub fn unique_letter_string(s: String) -> i32 {
        // 每个大写字母记录最近两次出现位置 (k, j)，初始化为 -1
        let mut k = vec![-1i64; 26];
        let mut j = vec![-1i64; 26];
        let mut res: i64 = 0;
        let n = s.len() as i64;
        for (i, b) in s.bytes().enumerate() {
            let c = (b - b'A') as usize;
            let i = i as i64;
            // 当前字符对结果的全部贡献
            res += (i - j[c]) * (j[c] - k[c]);
            k[c] = j[c];
            j[c] = i;
        }
        // 收尾：把每个字母最后一次出现延伸到串尾
        for c in 0..26 {
            res += (n - j[c]) * (j[c] - k[c]);
        }
        (res % 1000000007) as i32
    }
}
