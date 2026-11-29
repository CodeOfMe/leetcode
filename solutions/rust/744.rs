// 744. Find Smallest Letter Greater Than Target
impl Solution {
    pub fn next_greatest_letter(letters: Vec<char>, target: char) -> char {
        // 二分查找第一个严格大于 target 的字符（对应 Python 的 bisect_right），
        // 取模保证索引不越界（找不到时回绕到首字符）
        let n = letters.len();
        let mut lo = 0usize;
        let mut hi = n;
        while lo < hi {
            let mid = lo + (hi - lo) / 2;
            if letters[mid] <= target {
                lo = mid + 1; // 第一个 > target
            } else {
                hi = mid;
            }
        }
        letters[lo % n]
    }
}
