// 658. Find K Closest Elements
impl Solution {
    // 找到插入位置后向两侧扩展，比较与 x 的距离选出 k 个最近元素
    pub fn find_closest_elements(arr: Vec<i32>, k: i32, x: i32) -> Vec<i32> {
        let n = arr.len();
        let mut ind = arr.binary_search(&x).unwrap_or(n);

        if ind > 0 && ind < n && x - arr[ind - 1] < arr[ind] - x {
            ind -= 1;
        }

        let mut l = ind as i32;
        let mut r = l + 1;
        for _ in 0..k - 1 {
            if r >= n as i32 || (l > 0 && x - arr[(l - 1) as usize] <= arr[r as usize] - x) {
                l -= 1;
            } else {
                r += 1;
            }
        }
        arr[l as usize..r as usize].to_vec()
    }
}
