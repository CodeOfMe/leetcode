// 767. Reorganize String
impl Solution {
    // 忠实还原 Python 的 Counter.most_common 贪心：每次取剩余频次最高的字符，
    // 若与上一个相同或计数为 0，则退到次高；都不可用则返回空串。
    // most_common 按频次降序、同频次保持首次出现顺序（稳定）。
    pub fn reorganize_string(s: String) -> String {
        let mut cnt = [0i32; 26];
        let mut order: Vec<usize> = Vec::new();
        for ch in s.chars() {
            let idx = (ch as u8 - b'a') as usize;
            if cnt[idx] == 0 {
                order.push(idx);
            }
            cnt[idx] += 1;
        }
        let distinct = order.len();

        let mut res: Vec<u8> = Vec::new();
        let n = s.len();
        while res.len() < n {
            // most_common：按 cnt 降序的稳定排序
            let mut mc = order.clone();
            mc.sort_by(|a, b| cnt[*b].cmp(&cnt[*a]));
            let mut i = 0;
            let mut c = mc[0];
            while i + 1 < distinct &&
                  ((!res.is_empty() && res[res.len() - 1] == (c as u8 + b'a')) || cnt[c] == 0) {
                i += 1;
                c = mc[i];
            }
            if cnt[c] == 0 || (!res.is_empty() && res[res.len() - 1] == (c as u8 + b'a')) {
                return String::new();
            }
            res.push(c as u8 + b'a');
            cnt[c] -= 1;
        }
        String::from_utf8(res).unwrap()
    }
}
