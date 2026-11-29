// 493. Reverse Pairs
impl Solution {
    // 升序数组中第一个 >= target 的下标。
    fn lower_bound(a: &[i64], target: i64) -> usize {
        let (mut lo, mut hi) = (0usize, a.len());
        while lo < hi {
            let mid = (lo + hi) / 2;
            if a[mid] < target {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo
    }

    // 分治合并并统计逆序对：对每个 r in right，
    // add = len(left) - lower_bound(left, 2*r)，add 为 0 即停止。
    fn merge_sort(v: &[i64], res: &mut i64) -> Vec<i64> {
        let n = v.len();
        if n <= 1 {
            return v.to_vec();
        }
        let mid = n / 2;
        let left = Self::merge_sort(&v[..mid], res);
        let right = Self::merge_sort(&v[mid..], res);

        for &r in right.iter() {
            let add = left.len() - Self::lower_bound(&left, 2 * r);
            if add == 0 {
                break;
            }
            *res += add as i64;
        }

        // 归并 left + right
        let mut out: Vec<i64> = Vec::with_capacity(n);
        let (mut i, mut j) = (0usize, 0usize);
        while i < left.len() && j < right.len() {
            if left[i] <= right[j] {
                out.push(left[i]);
                i += 1;
            } else {
                out.push(right[j]);
                j += 1;
            }
        }
        while i < left.len() {
            out.push(left[i]);
            i += 1;
        }
        while j < right.len() {
            out.push(right[j]);
            j += 1;
        }
        out
    }

    pub fn reverse_pairs(nums: Vec<i32>) -> i32 {
        let mut res: i64 = 0;
        let v: Vec<i64> = nums.into_iter().map(|x| x as i64).collect();
        Self::merge_sort(&v, &mut res);
        res as i32
    }
}
