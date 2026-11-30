// 321. Create Maximum Number

// 比较 a[i:] 与 b[j:] 的字典序，返回 >=0 表示 a[i:] >= b[j:]
fn lex_cmp(a: &[i32], i: usize, b: &[i32], j: usize) -> i32 {
    let (mut i, mut j) = (i, j);
    while i < a.len() && j < b.len() {
        if a[i] > b[j] {
            return 1;
        }
        if a[i] < b[j] {
            return -1;
        }
        i += 1;
        j += 1;
    }
    if i < a.len() {
        1 // 前缀相同，更长者更大
    } else if j < b.len() {
        -1
    } else {
        0
    }
}

// 从 arr 贪心选出长度为 l 的最大字典序子序列
fn make_arr(arr: &[i32], l: usize) -> Vec<i32> {
    let n = arr.len();
    let mut res = Vec::with_capacity(l);
    let mut i = 0usize;
    for r in (0..l).rev() {
        let end = n - r; // 搜索窗口 [i, end)，保证后面还够选 r 个
        let mut best = i;
        for j in (i + 1)..end {
            if arr[j] > arr[best] {
                best = j; // 严格 > 保证并列时取最左
            }
        }
        res.push(arr[best]);
        i = best + 1;
    }
    res
}

// 合并两个数组，使结果字典序最大
fn merge_arr(a: &[i32], b: &[i32]) -> Vec<i32> {
    let mut res = Vec::with_capacity(a.len() + b.len());
    let (mut i, mut j) = (0usize, 0usize);
    while i < a.len() && j < b.len() {
        if lex_cmp(a, i, b, j) >= 0 {
            res.push(a[i]);
            i += 1;
        } else {
            res.push(b[j]);
            j += 1;
        }
    }
    while i < a.len() {
        res.push(a[i]);
        i += 1;
    }
    while j < b.len() {
        res.push(b[j]);
        j += 1;
    }
    res
}

impl Solution {
    // 枚举从 nums1 取 m 个、从 nums2 取 k-m 个的所有组合，取最大
    pub fn max_number(nums1: Vec<i32>, nums2: Vec<i32>, k: i32) -> Vec<i32> {
        let k = k as usize;
        let mut best: Option<Vec<i32>> = None;
        for m in 0..=k {
            if m > nums1.len() || k - m > nums2.len() {
                continue;
            }
            let a1 = make_arr(&nums1, m);
            let a2 = make_arr(&nums2, k - m);
            let merged = merge_arr(&a1, &a2);
            match &best {
                None => best = Some(merged),
                Some(b) => {
                    if lex_cmp(&merged, 0, b, 0) > 0 {
                        best = Some(merged);
                    }
                }
            }
        }
        best.unwrap_or_default()
    }
}
