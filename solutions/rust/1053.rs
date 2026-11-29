// 1053. Previous Permutation With One Swap
impl Solution {
    // 从右往左扫描，维护 (值, 下标) 升序表。插入 (a[i], i) 后若前面有元素，
    // 其值必严格小于 a[i]（等值下标更大排后面），交换并结束。
    pub fn prev_perm_opt1(mut a: Vec<i32>) -> Vec<i32> {
        let mut pre: Vec<(i32, usize)> = Vec::new(); // 升序 (值, 下标)
        if a.is_empty() {
            return a;
        }
        let mut i = a.len() - 1;
        loop {
            let p = (a[i], i);
            // 二分找插入位置（等值时下标小的在前，等价 insort_left）
            let mut lo = 0usize;
            let mut hi = pre.len();
            while lo < hi {
                let mid = (lo + hi) / 2;
                if pre[mid].0 < p.0 || (pre[mid].0 == p.0 && pre[mid].1 < p.1) {
                    lo = mid + 1;
                } else {
                    hi = mid;
                }
            }
            pre.insert(lo, p);
            if lo > 0 {
                let j = pre[lo - 1].1;
                a.swap(i, j);
                break;
            }
            if i == 0 {
                break;
            }
            i -= 1;
        }
        a
    }
}
