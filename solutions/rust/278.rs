// 278. First Bad Version
impl Solution {
    pub fn first_bad_version(&self, n: i32) -> i32 {
        // 二分查找第一个坏版本：返回 r+1
        let (mut l, mut r) = (0i64, n as i64); // 用 i64 防止 (l+r) 溢出
        while l <= r {
            let mid = (l + r) / 2;
            if is_bad_version(mid as i32) {
                r = mid - 1; // 在左半部分继续找
            } else {
                l = mid + 1; // 当前不是坏版本
            }
        }
        (r + 1) as i32 // r 是最后一个好版本，r+1 即第一个坏版本
    }
}

// 平台预先提供的 API。这里给出占位定义以保证单文件自洽编译；
// LeetCode 环境下由平台提供同名自由函数 is_bad_version。
fn is_bad_version(_version: i32) -> bool {
    false
}
