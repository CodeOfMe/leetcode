// 395. Longest Substring with At Least K Repeating Characters
impl Solution {
    pub fn longest_substring(s: String, k: i32) -> i32 {
        let chars: Vec<char> = s.chars().collect();
        Self::solve(&chars, 0, chars.len(), k)
    }

    // 递归实现：在子串 [lo, hi) 上求满足条件的最长子串长度
    fn solve(s: &[char], lo: usize, hi: usize, k: i32) -> i32 {
        let len = (hi - lo) as i32;
        // 统计每个字符在当前子串中的出现次数
        let mut count = [0i32; 26];
        for i in lo..hi {
            count[(s[i] as u8 - b'a') as usize] += 1;
        }

        // 获取所有出现次数小于 k 的字符的位置索引，包括首尾位置
        let mut br: Vec<i64> = vec![lo as i64 - 1];
        for i in lo..hi {
            if count[(s[i] as u8 - b'a') as usize] < k {
                br.push(i as i64);
            }
        }
        br.push(hi as i64);

        // 如果分割后的子串只有一个，则返回原字符串长度；
        // 否则递归计算每个子串的最大满足条件的长度并取最大值
        if br.len() == 2 {
            return len;
        }
        let mut best = 0;
        for i in 1..br.len() {
            let sub = Self::solve(s, (br[i - 1] + 1) as usize, br[i] as usize, k);
            if sub > best {
                best = sub;
            }
        }
        best
    }
}
