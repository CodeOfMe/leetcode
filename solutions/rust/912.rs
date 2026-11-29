// 912. Sort an Array
// 三路快排。检查环境无 rand crate，这里取中点作为枢轴以避免有序输入退化成 O(n^2)。
impl Solution {
    pub fn sort_array(mut nums: Vec<i32>) -> Vec<i32> {
        let n = nums.len();
        if n > 0 {
            Self::qs(&mut nums, 0, n - 1);
        }
        nums
    }

    fn qs(a: &mut [i32], lo: usize, hi: usize) {
        if lo >= hi {
            return;
        }
        let pivot = a[(lo + hi) / 2];
        let mut l = lo;
        let mut i = lo;
        let mut g = hi;
        loop {
            if a[i] < pivot {
                a.swap(l, i);
                l += 1;
                i += 1;
            } else if a[i] > pivot {
                a.swap(g, i);
                if g == 0 { break; }
                g -= 1;
            } else {
                i += 1;
            }
            if i > g { break; }
        }
        if l > 0 {
            Self::qs(a, lo, l - 1);
        }
        if g + 1 <= hi {
            Self::qs(a, g + 1, hi);
        }
    }
}
