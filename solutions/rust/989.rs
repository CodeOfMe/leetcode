// 989. Add to Array-Form of Integer
impl Solution {
    pub fn add_to_array_form(mut a: Vec<i32>, mut k: i32) -> Vec<i32> {
        // 从末位开始把 K 逐位加进去
        for i in (0..a.len()).rev() {
            let t = a[i] + k;
            a[i] = t % 10;
            k = t / 10;
        }
        // 剩余 K 的数字逆序放入 head，再整体反转拼接
        let mut head: Vec<i32> = Vec::new();
        while k > 0 {
            head.push(k % 10);
            k /= 10;
        }
        head.reverse();
        head.extend(a);
        head
    }
}
